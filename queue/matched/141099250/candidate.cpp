unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2120[];   // 0x00000001416D2120

struct Bound_141099250
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* pFirst;                           // 0x28
    void* pSecond;                          // 0x30
};
struct Source14111D980
{
    unsigned long long nId;                 // 0x00
    Bound_141099250 tBound;                 // 0x08
};
struct Event141099250
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141099250 tBound;                 // 0x10
};

__forceinline void CopyBound_141099250(Bound_141099250* pTo, const Bound_141099250* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Constructor from the message: copies the id, then the bound count and two pointers, then sets the final vtable.
// 0x0000000141099250
Event141099250* sub_0000000141099250(Event141099250* pEvent, const Source14111D980* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141099250(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2120;
    return pEvent;
}
