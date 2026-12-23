unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF950[];   // 0x00000001417BF950

struct Bound_14111D980
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* pFirst;                           // 0x28
    void* pSecond;                          // 0x30
};
struct Source14111D980
{
    unsigned long long nId;                 // 0x00
    Bound_14111D980 tBound;                 // 0x08
};
struct Event14111D980
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14111D980 tBound;                 // 0x10
};

__forceinline void CopyBound_14111D980(Bound_14111D980* pTo, const Bound_14111D980* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Constructor from the message: copies the id, then the bound count and two pointers, then sets the final vtable.
// 0x000000014111D980
Event14111D980* sub_000000014111D980(Event14111D980* pEvent, const Source14111D980* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_14111D980(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BF950;
    return pEvent;
}
