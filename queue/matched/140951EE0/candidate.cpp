struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300

struct List_0000000140951EE0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    char unk0x10[0x38 - 0x10];
};

struct Owner_0000000140951EE0
{
    char unk0x000[0x1C0];
    List_0000000140951EE0 lists[3];         // 0x1C0
};

struct Context_0000000140951EE0
{
    char unk0x0000[0x13B8];
    char registry[0x10];                    // 0x13B8
};

// Unregisters every entry of the three lists (kind 0xB) and empties them.
// 0x0000000140951EE0
void sub_0000000140951EE0(Owner_0000000140951EE0* pOwner, Context_0000000140951EE0* pContext)
{
    for (int i = 0; i < 3; ++i)
    {
        List_0000000140951EE0& list = pOwner->lists[i];
        for (void** p = list.pData, ** pEnd = list.pData + list.nCount; p != pEnd; ++p)
        {
            if (*p)
                sub_00000001409A3300((Registry_1409A3300*)pContext->registry, 0xB, *p);
        }
        list.nCount = 0;
    }
}
