struct sub_0000000140920BC0_Inner
{
    void* pUnk00;
    void* pValue;                           // 0x08
};

struct sub_0000000140920BC0_Owner
{
    void* pUnk00;
    sub_0000000140920BC0_Inner* pInner;     // 0x08
};

struct sub_0000000140920BC0_Entry
{
    void* pValue;                           // 0x00
    char aUnk08[9];
    unsigned char nState;                   // 0x11
    char aUnk12[0x1E];
};

struct sub_0000000140920BC0_List
{
    unsigned int nCount;
    char aUnk04[0x2C];
    sub_0000000140920BC0_Entry aEntries[1]; // 0x30
};

void sub_000000014090DBF0(sub_0000000140920BC0_Inner* pInner, void* pContext, unsigned char nKind);   // 0x000000014090DBF0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140920BC0
// 0x0000000140920BC0
void sub_0000000140920BC0(sub_0000000140920BC0_Owner* pThis, void* pContext, sub_0000000140920BC0_List* pList)
{
    void* pValue = pThis->pInner->pValue;
    sub_0000000140920BC0_Entry* pEntry = &pList->aEntries[pList->nCount++];
    [&]() -> void
    {
        pEntry->pValue = pValue;
        pEntry->nState = pEntry->nState != 2 ? 1 : 3;
        sub_000000014090DBF0(pThis->pInner, pContext, 9);
    }();
}
