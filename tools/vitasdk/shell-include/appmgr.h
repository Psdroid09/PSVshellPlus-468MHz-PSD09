#include <psp2/appmgr.h>
#ifdef __cplusplus
extern "C" {
#endif
SceInt32 sceAppMgrGetAppIdByAppId(SceInt32 appId);
#ifdef __cplusplus
}
#endif
/* Same sentinels used by upstream PSVshellPlus v1.4. */
#define SCE_APPMGR_APP_ID_ACTIVE (-4)
#define SCE_APPMGR_APP_ID_GAME (-3)
