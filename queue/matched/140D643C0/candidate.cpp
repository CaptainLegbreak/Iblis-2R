// Re-links the item when it changed (or when forced): unlinks the old item's handle (+0x40) through
// 0x140D1AF40 and links the new one through 0x140D1A5E0 with the slot at +0x4C0. Returns the first error.
struct Item_140D643C0
{
    char _unk0x00[0x40];
    void* pHandle;                          // 0x40
};

struct Owner_140D643C0
{
    char _unk0x000[0x88];
    void* pContext;                         // 0x88
    char _unk0x090[0x430];
    void* pSlot;                            // 0x4C0
};

int sub_0000000140D1AF40(void* pHandle, void* p2, void* p3);   // 0x0000000140D1AF40
int sub_0000000140D1A5E0(void* pContext, void* pHandle, void* p3, void* p4, void* p5);   // 0x0000000140D1A5E0

// 0x0000000140D643C0
int sub_0000000140D643C0(Owner_140D643C0* pOwner, Item_140D643C0* pOld, Item_140D643C0* pNew, bool bForce)
{
    if (pOld == pNew && !bForce)
        return 0;
    if (pOld && pOld->pHandle)
    {
        int nResult = sub_0000000140D1AF40(pOld->pHandle, pOwner->pContext, 0);
        if (nResult)
            return nResult;
    }
    void** ppSlot = &pOwner->pSlot;
    int nResult = sub_0000000140D1A5E0(pNew->pHandle, pOwner->pContext, 0, *ppSlot, ppSlot);
    if (nResult)
        return nResult;
    return 0;
}
