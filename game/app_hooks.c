#include "app_title.h"
#include "sonic_cd_widescreen.h"
#include "sonic_cd_limits.h"
#include "standalone_services.h"
extern const SegaCDNativeProgram *segacd_standalone_program(void);
extern int segacd_standalone_bind_inputs(const uint8_t *,size_t,const char *);
extern int segacd_standalone_accept_bios(const uint8_t *,size_t);
extern int segacd_standalone_accept_disc(const uint8_t *);
extern void segacd_standalone_qualify_regions(SegaCDMachine *);
static void *view_create(SegaCDMachine *m,const SegaCDNativeProgram *p){return segacd_widescreen_create(m,p);}
static int view_prepare(void *v,unsigned w){return segacd_widescreen_prepare(v,w);}
static const uint32_t *view_frame(void *v,unsigned *w,unsigned *h,unsigned *p){return segacd_widescreen_frame(v,w,h,p);}
static void view_stats(void *v,uint64_t *a,uint64_t *b,uint64_t *c){segacd_widescreen_stats(v,a,b,c);}
static int view_destroy(void *v){return segacd_widescreen_destroy(v);}
const SegaCDAppTitle segacd_app_title={
    "Sonic CD","v0.0.6","sonic-cd.brm","sonic-cd-settings.ini","boxart.tga",
    SEGACD_SONIC_CD_MAX_VIEW_WIDTH,1,
    segacd_standalone_program,segacd_standalone_bind_inputs,
    segacd_standalone_accept_bios,segacd_standalone_accept_disc,
    segacd_standalone_services_install,segacd_standalone_qualify_regions,
    view_create,view_prepare,view_frame,view_stats,view_destroy
};
