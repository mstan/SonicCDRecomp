#include "sonic_cd_render.h"
#include "sonic_cd_view.h"
#include "genesis_dac.h"
#include "genesis_tile_row.h"

#include <string.h>

static uint16_t be16(const uint8_t *p)
{ return (uint16_t)(((uint16_t)p[0] << 8) | p[1]); }

static uint16_t vword(const GVDP *v, unsigned address)
{ return (uint16_t)(((uint16_t)v->vram[address & 0xffffu] << 8) |
                    v->vram[(address + 1u) & 0xffffu]); }

static int plane_tiles(unsigned code)
{ return code == 1 ? 64 : code == 3 ? 128 : 32; }

/* Lift a wrapped VDP coordinate into the original camera's world interval.
 * Use integer arithmetic with a specified tie direction on every host. */
static int lift(int wrapped, int target, int period)
{
    int delta = target - wrapped;
    int rounds = delta >= 0 ? (delta + period / 2) / period :
                              -((-delta + period / 2) / period);
    return wrapped + rounds * period;
}

typedef struct {
    const SegaCDWorldMap *world;
    const GVDP *vdp;
} NativeMargins;

static bool native_margin_tile(void *user, unsigned plane, int screen_x,
                                int screen_y, int plane_x, int plane_y,
                                uint16_t *tile)
{
    const NativeMargins *m = (const NativeMargins *)user;
    const GVDP *v = m->vdp;
    if (!m->world) {
        /* WARP__.MMD uploads 40 columns into a 64-column plane. Continue
         * that authored background across the margins, keeping its live
         * vertical scroll, palette animation and central Sonic sprites. */
        if (plane != SEGACD_WORLD_BACKGROUND) return false;
        int x = plane_x % 320;
        if (x < 0) x += 320;
        unsigned base = (v->reg[4] & 7u) << 13;
        *tile = vword(v, base + (((unsigned)plane_y & 255u) / 8u * 64u +
                                  (unsigned)x / 8u) * 2u);
        return true;
    }
    int wpx = plane_tiles(v->reg[16] & 3u) * 8;
    int hpx = plane_tiles((v->reg[16] >> 4) & 3u) * 8;
    int x, y;
    if (plane == SEGACD_WORLD_FOREGROUND) {
        int camera_x = be16(m->world->main_ram + 0x1926);
        int camera_y = be16(m->world->main_ram + 0x192a);
        x = lift(plane_x & (wpx - 1), camera_x + screen_x, wpx);
        y = lift(plane_y & (hpx - 1), camera_y + screen_y, hpx);
        if (x < 0 || x >= (int)m->world->plane_width[0] * 256) return false;
    } else {
        SegaCDWorldBackgroundBand band;
        if (segacd_world_background_band_at(m->world, screen_y, &band) !=
            SEGACD_WORLD_OK) return false;
        x = plane_x & (wpx - 1);
        if (!band.static_x) x = lift(x, band.camera_x + screen_x, wpx);
        y = lift(plane_y & (hpx - 1), band.camera_y + screen_y, hpx);
    }
    SegaCDWorldResult result = segacd_world_pattern_at_native(m->world,
                                     (SegaCDWorldPlane)plane, x, y, tile);
    if (result == SEGACD_WORLD_EMPTY) *tile = 0;
    return result == SEGACD_WORLD_OK || result == SEGACD_WORLD_EMPTY;
}

int segacd_render_native_scanline(const SegaCDWorldMap *world, GVDP *v,
                                  unsigned line, unsigned width,
                                  unsigned left_margin, uint32_t *argb)
{
    if (!v || !argb || line >= 224 || width < 320 ||
        width > SEGACD_SONIC_CD_MAX_VIEW_WIDTH || left_margin > width - 320)
        return 0;
    NativeMargins margins = {world, v};
    GVDPExpandedView view = {native_margin_tile, &margins, NULL, NULL, 0};
    uint32_t palette[GVDP_OUTPUT_PALETTE_SIZE];
    for (unsigned i = 0; i < GVDP_OUTPUT_PALETTE_SIZE; ++i)
        palette[i] = i < GVDP_TOTAL_PALETTE ?
            genesis_dac_cram_to_argb(v->cram[i % 64u], (int)(i / 64u)) : 0xff000000u;
    for (unsigned out = 0; out < width;) {
        GVDPRasterRow row;
        uint8_t indices[GVDP_MAX_WIDTH];
        unsigned count = width - out;
        if (count > GVDP_MAX_WIDTH) count = GVDP_MAX_WIDTH;
        if (!gvdp_capture_scanline_slice(v, (int)line, &row,
                (int)out - (int)left_margin, count, &view)) return 0;
        unsigned background_margin = (width - 320u) / 2u;
        if (world && left_margin != background_margin) {
            /* The foreground opens away from the stage edge. Background
             * scenery keeps its own centered projection even on these warm
             * native-SAT frames. Compose the engine's owned plane-B layer
             * from that origin; neither capture changes guest flags. */
            GVDPRasterRow background;
            if (!gvdp_capture_scanline_slice(v, (int)line, &background,
                    (int)out - (int)background_margin, count, &view)) return 0;
            memcpy(row.plane_b, background.plane_b, count);
        }
        if (gvdp_compose_captured(&row, indices) != (int)count) return 0;
        for (unsigned i = 0; i < count; ++i) argb[out + i] = palette[indices[i]];
        out += count;
    }
    return 1;
}

/* Span boundaries include every tile/layout/wrap boundary. Rebuild from the
 * current published world and live raster VRAM; no persistent art cache. */
static void world_row(GenesisTileRow *row,const SegaCDWorldMap *world,const GVDP *v,
                       SegaCDWorldPlane plane,int x,int y,int *valid)
{
    uint16_t attr = 0;
    memset(row,0,sizeof *row);
    row->remaining=8-(x&7);
    /* The foreground has authored horizontal ends. Vertical addressing keeps
     * the original game's 0x800-pixel wrap, including objects crossing it. */
    if (plane == SEGACD_WORLD_FOREGROUND &&
        (x < 0 || x >= (int)world->plane_width[0] * 256)) return;
    SegaCDWorldResult result = segacd_world_pattern_at_native(world, plane,
                                                              x, y, &attr);
    if (result == SEGACD_WORLD_INVALID) *valid=0;
    if (result != SEGACD_WORLD_OK && result != SEGACD_WORLD_EMPTY) return;
    gtile_row_begin(row,v->vram,attr,x,y);
}
/* Preserve palette/priority bits even for transparent pattern pixels. */
static uint8_t packed_row_pixel(GenesisTileRow *row)
{
    unsigned nib=(row->bits>>row->shift)&15u;
    row->shift+=row->step;--row->remaining;
    return (uint8_t)(row->palette|nib|(nib?0x40u:0u)|((row->attr>>8)&0x80u));
}

static void sprites(const SegaCDRender *r, const GVDP *v, unsigned line,
                    int left_margin)
{
    memset(r->sprite_line, 0, r->width);
    int margin = ((int)r->width - 320) / 2;
    for (size_t i = 0; i < r->scene->piece_count; ++i) {
        const SegaCDScenePiece *p = &r->scene->pieces[i];
        int w = (((p->size >> 2) & 3) + 1) * 8;
        int h = ((p->size & 3) + 1) * 8;
        int sy = (int)line - p->y;
        if (sy < 0 || sy >= h) continue;
        int left = p->x + (p->world_relative ?
                          (p->camera_mode == 1 ? left_margin : margin) :
                          p->hud_slot ? 0 : margin);
        int first = left < 0 ? -left : 0;
        int end = (int)r->width - left;
        if (end > w) end = w;
        if (p->tile_attribute & 0x1000u) sy = h - 1 - sy;
        for (int dx = first; dx < end; ++dx) {
            int out = left + dx;
            if (r->sprite_line[out] & 0x40u) continue;
            int sx = p->tile_attribute & 0x0800u ? w - 1 - dx : dx;
            unsigned tile = ((p->tile_attribute & 0x07ffu) +
                              (unsigned)(sx / 8) * (unsigned)(h / 8) +
                              (unsigned)(sy / 8)) & 0x07ffu;
            unsigned address = tile * 32u + ((unsigned)sy & 7u) * 4u +
                                ((unsigned)sx & 7u) / 2u;
            unsigned byte = v->vram[address];
            unsigned nib = sx & 1 ? byte & 15u : byte >> 4;
            if (nib) r->sprite_line[out] = (uint8_t)(0x40u | nib |
                ((p->tile_attribute >> 9) & 0x30u) |
                ((p->tile_attribute >> 8) & 0x80u));
        }
    }
}

int segacd_render_scanline(const SegaCDRender *r, const GVDP *v,
                           unsigned line, uint32_t *argb, size_t pixels)
{
    SegaCDWorldBackgroundBand band;
    if (!r || !v || !argb || !r->world || !r->world->valid ||
        !r->scene || r->scene->status != SEGACD_SCENE_OK ||
        !r->sprite_line || r->width < 320 ||
        r->width > SEGACD_SONIC_CD_MAX_VIEW_WIDTH ||
        r->sprite_line_bytes < r->width || pixels < r->width || line >= 224)
        return 0;
    /* Standard H40, noninterlaced, full-plane vertical scroll. Other original
     * display modes continue through the unmodified native VDP renderer. */
    if (!(v->reg[12] & 1) || (v->reg[12] & 6) || (v->reg[11] & 4) ||
        v->reg[17] || v->reg[18] ||
        segacd_world_background_band_at(r->world, (int32_t)line, &band) !=
            SEGACD_WORLD_OK) return 0;
    int wpx = plane_tiles(v->reg[16] & 3u) * 8;
    int hpx = plane_tiles((v->reg[16] >> 4) & 3u) * 8;
    unsigned hmode = v->reg[11] & 3u;
    unsigned hrow = hmode == 0 ? 0 : hmode == 2 ? line & ~7u : line;
    unsigned hbase = (v->reg[13] & 63u) << 10;
    int hsa = vword(v, hbase + hrow * 4u) & 0x3ff;
    int hsb = vword(v, hbase + hrow * 4u + 2u) & 0x3ff;
    int vya = (int)line + (v->vsram[0] & 0x3ff);
    int vyb = (int)line + (v->vsram[1] & 0x3ff);
    int camera_x = be16(r->world->main_ram + 0x1926);
    int camera_y = be16(r->world->main_ram + 0x192a);
    int world_y_a = lift(vya & (hpx - 1), camera_y + (int)line, hpx);
    int world_y_b = lift(vyb & (hpx - 1), band.camera_y + (int)line, hpx);
    unsigned backdrop = v->reg[7] & 63u;
    int left_margin = (int)segacd_view_left_margin(r->width,(unsigned)camera_x);
    int background_margin = ((int)r->width - 320) / 2;
    int shadow_mode = (v->reg[12] & 8) != 0;
    int valid=1;
    GenesisTileRow foreground={0},background={0};
    uint32_t palette[3][64];
    for(int level=0;level<(shadow_mode?3:1);++level)
        for(unsigned color=0;color<64;++color)
            palette[level][color]=genesis_dac_cram_to_argb(v->cram[color],level);
    sprites(r, v, line,left_margin);
    for (unsigned out = 0; out < r->width; ++out) {
        int x = (int)out - left_margin;
        if(!foreground.remaining) {
            int xa=lift((x-hsa)&(wpx-1),camera_x+x,wpx);
            world_row(&foreground,r->world,v,SEGACD_WORLD_FOREGROUND,xa,world_y_a,&valid);
        }
        if(!background.remaining) {
            /* Moving from the edge anchor to a centered foreground view
             * must not drag a static background to the right. Its own live
             * scroll remains relative to the same origin from frame one. */
            int background_x=(int)out-background_margin;
            int xb=(background_x-hsb)&(wpx-1);
            if(!band.static_x)xb=lift(xb,band.camera_x+background_x,wpx);
            world_row(&background,r->world,v,SEGACD_WORLD_BACKGROUND,xb,world_y_b,&valid);
        }
        uint8_t a=packed_row_pixel(&foreground),b=packed_row_pixel(&background);
        uint8_t s = r->sprite_line[out];
        int highlight_operator = shadow_mode && (s & 0x7fu) == 0x7eu;
        int shadow_operator = shadow_mode && (s & 0x7fu) == 0x7fu;
        int sprite_opaque = (s & 0x40u) && !highlight_operator && !shadow_operator;
        unsigned color;
        if (sprite_opaque && (s & 0x80u)) color = s & 63u;
        else if ((a & 0xc0u) == 0xc0u) color = a & 63u;
        else if ((b & 0xc0u) == 0xc0u) color = b & 63u;
        else if (sprite_opaque) color = s & 63u;
        else if (a & 0x40u) color = a & 63u;
        else if (b & 0x40u) color = b & 63u;
        else color = backdrop;
        int shading = GENESIS_DAC_NORMAL;
        if (shadow_mode) {
            int shadow = !((sprite_opaque && (s & 0x80u)) ||
                            (a & 0xc0u) == 0xc0u || (b & 0xc0u) == 0xc0u);
            if (shadow_operator) shadow = 1;
            if (highlight_operator) {
                if (shadow) shadow = 0;
                else shading = GENESIS_DAC_HIGHLIGHT;
            }
            if (shadow) shading = GENESIS_DAC_SHADOW;
        }
        if (!(v->reg[1] & 0x40u)) { color = backdrop; shading = GENESIS_DAC_NORMAL; }
        argb[out] = palette[shading][color];
    }
    return valid;
}
