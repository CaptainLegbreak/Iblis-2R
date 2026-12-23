struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10

struct List_00000001409C4B30
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    char unk0x10[0x38 - 0x10];
};

struct Owner_00000001409C4B30
{
    char unk0x000[0x1C0];
    List_00000001409C4B30 lists[3];         // 0x1C0
};

struct Context_00000001409C4B30
{
    char unk0x0000[0x13B8];
    char registry[0x10];                    // 0x13B8
};

// Unregisters every entry of the three lists (kind 0xB) and empties them.
// 0x00000001409C4B30
void sub_00000001409C4B30(Owner_00000001409C4B30* pOwner, Context_00000001409C4B30* pContext)
{
    for (int i = 0; i < 3; ++i)
    {
        List_00000001409C4B30& list = pOwner->lists[i];
        for (void** p = list.pData, ** pEnd = list.pData + list.nCount; p != pEnd; ++p)
        {
            if (*p)
                sub_0000000140A15F10((Registry_140A15F10*)pContext->registry, 0xB, *p);
        }
        list.nCount = 0;
    }
}
