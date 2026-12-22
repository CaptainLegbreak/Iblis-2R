// 0x00000001400D7470  stops a handle if it is active (two ways, depending on the lookup), then clears it

struct sub_00000001400D7470_Handle
{
    int nId;          // 0x00
    bool bActive;     // 0x04
};

int sub_00000001401501D0(bool bFlag, int nId, int nInstance);    // 0x00000001401501D0
void sub_00000001401504C0(int nIndex, int nArg);                  // 0x00000001401504C0
void sub_00000001401503B0(int nId, bool bFlag, int nInstance);    // 0x00000001401503B0

// 0x00000001400D7470
void sub_00000001400D7470(void* pThis, sub_00000001400D7470_Handle* pHandle, int* pInstance, bool bFlag)
{
    if (pHandle->bActive)
    {
        int nId = pHandle->nId;
        int nIndex = sub_00000001401501D0(bFlag, nId, *pInstance);
        if (nIndex != -1)
        {
            sub_00000001401504C0(nIndex, 0);
        }
        else
        {
            sub_00000001401503B0(nId, bFlag, *pInstance);
        }
        pHandle->bActive = false;
        *pInstance = -1;
    }
}
