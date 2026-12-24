// 0x00000001400BFC70  stops a handle if it is active (two ways, depending on the lookup), then clears it

struct sub_00000001400BFC70_Handle
{
    int nId;          // 0x00
    bool bActive;     // 0x04
};

int sub_0000000140125080(bool bFlag, int nId, int nInstance);    // 0x0000000140125080
void sub_0000000140125390(int nIndex, int nArg);                  // 0x0000000140125390
bool sub_0000000140125260(int nId, bool bFirst, int nOwnerId);   // 0x0000000140125260

// 0x00000001400BFC70
void sub_00000001400BFC70(void* pThis, sub_00000001400BFC70_Handle* pHandle, int* pInstance, bool bFlag)
{
    if (pHandle->bActive)
    {
        int nId = pHandle->nId;
        int nIndex = sub_0000000140125080(bFlag, nId, *pInstance);
        if (nIndex != -1)
        {
            sub_0000000140125390(nIndex, 0);
        }
        else
        {
            sub_0000000140125260(nId, bFlag, *pInstance);
        }
        pHandle->bActive = false;
        *pInstance = -1;
    }
}
