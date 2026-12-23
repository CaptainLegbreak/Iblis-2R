struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10

struct List_1409D3820
{
    void** pItems;              // 0x00
    unsigned long long nCount;  // 0x08
    char pad10[0x38 - 0x10];
};

struct Owner_1409D3820
{
    char pad000[0x208];
    List_1409D3820 aLists[3];   // 0x208
};

struct Context_1409D3820
{
    char pad0000[0x13B8];
    char tRegistry[8];          // 0x13B8
};

// Hands every item of the three lists back to the registry and empties the lists.
// 0x00000001409D3820
void sub_00000001409D3820(Owner_1409D3820* pThis, Context_1409D3820* pContext)
{
    for (unsigned long long i = 0; i < 3; ++i)
    {
        List_1409D3820& tList = pThis->aLists[i];
        void** ppEnd = tList.pItems + tList.nCount;
        for (void** ppItem = tList.pItems; ppItem != ppEnd; ++ppItem)
        {
            if (*ppItem)
                sub_0000000140A15F10((Registry_140A15F10*)pContext->tRegistry, 0xB, *ppItem);
        }
        tList.nCount = 0;
    }
}
