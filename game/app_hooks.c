#include "app_title.h"
#include "sonic_cd_widescreen.h"
#include "sonic_cd_limits.h"
#include "standalone_services.h"
#include "original_inputs.h"
#include <string.h>
static int accept_bios(const uint8_t *bytes,size_t size)
{
    return size==SEGACD_BIOS_BYTES&&segacd_program_image_matches(bytes,size,
        "807384678ef259494d943eddb6954dfc7069693d0dde0c424e2028488d88e81a");
}
static int accept_disc(const uint8_t *sha256)
{
    static const uint8_t qualified[32]={
        0x4e,0x82,0x20,0x10,0xe4,0x20,0x92,0x68,0x1b,0x23,0x8d,0xdc,0x7c,0xbf,0xf4,0x18,
        0x02,0xc0,0xcf,0xc0,0x06,0xc9,0xb1,0x51,0x0d,0xce,0xbd,0x6b,0x9d,0xd4,0x52,0xb1};
    return sha256&&!memcmp(qualified,sha256,sizeof qualified);
}
static void *view_create(SegaCDMachine *m,const SegaCDNativeProgram *p){return segacd_widescreen_create(m,p);}
static int view_prepare(void *v,unsigned w){return segacd_widescreen_prepare(v,w);}
static const uint32_t *view_frame(void *v,unsigned *w,unsigned *h,unsigned *p){return segacd_widescreen_frame(v,w,h,p);}
static void view_stats(void *v,uint64_t *a,uint64_t *b,uint64_t *c){segacd_widescreen_stats(v,a,b,c);}
static int view_destroy(void *v){return segacd_widescreen_destroy(v);}
const SegaCDAppTitle segacd_app_title={
    "Sonic CD","v0.0.7","sonic-cd.brm","sonic-cd-settings.ini","boxart.jpg",
    SEGACD_SONIC_CD_MAX_VIEW_WIDTH,1,
    segacd_app_program,segacd_app_bind_original,accept_bios,accept_disc,
    segacd_standalone_services_install,segacd_app_qualify_regions,
    view_create,view_prepare,view_frame,view_stats,view_destroy,
    segacd_standalone_services_stats
};
