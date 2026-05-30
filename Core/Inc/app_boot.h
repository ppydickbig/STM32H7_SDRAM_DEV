#ifndef __APP_BOOT_H__
#define __APP_BOOT_H__

#ifdef __cplusplus
extern "C" {
#endif

void App_ReleaseWarmResetPeripherals(void);
void App_BoardBringUp(void);

#ifdef __cplusplus
}
#endif

#endif
