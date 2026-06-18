#ifndef USER_BSP_BSP_SYNC_H
#define USER_BSP_BSP_SYNC_H

#ifdef __cplusplus
extern "C" {
#endif

void Bsp_Sync_Init(void);
void Bsp_Sync_Start(void);
void Bsp_Sync_EnableTimerReload(void);
void Bsp_Sync_DisableTimerReload(void);
void Bsp_Sync_Stop(void);

#ifdef __cplusplus
}
#endif

#endif /* USER_BSP_BSP_SYNC_H */
