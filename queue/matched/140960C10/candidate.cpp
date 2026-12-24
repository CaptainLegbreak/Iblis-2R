struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300

struct List_140960C10
{
    void** pItems;              // 0x00
    unsigned long long nCount;  // 0x08
    char pad10[0x38 - 0x10];
};

struct Owner_140960C10
{
    char pad000[0x208];
    List_140960C10 aLists[3];   // 0x208
};

struct Context_140960C10
{
    char pad0000[0x13B8];
    char tRegistry[8];          // 0x13B8
};

// Hands every item of the three lists back to the registry and empties the lists.
// 0x0000000140960C10
void sub_0000000140960C10(Owner_140960C10* pThis, Context_140960C10* pContext)
{
    for (unsigned long long i = 0; i < 3; ++i)
    {
        List_140960C10& tList = pThis->aLists[i];
        void** ppEnd = tList.pItems + tList.nCount;
        for (void** ppItem = tList.pItems; ppItem != ppEnd; ++ppItem)
        {
            if (*ppItem)
                sub_00000001409A3300((Registry_1409A3300*)pContext->tRegistry, 0xB, *ppItem);
        }
        tList.nCount = 0;
    }
}
