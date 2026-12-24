#include <new>

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
struct String_000000014005D040
{
    void* aData[2];

    String_000000014005D040(const String_000000014005D040& other);   // 0x000000014005D040
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AEDE0[];   // 0x00000001416AEDE0

struct Bound_140C8FC50
{
    String_000000014005D040 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pFirst;                           // 0x50
    void* pSecond;                          // 0x58
};
struct Event140C8FC50
{
    void** pVTable;                         // 0x00
    Bound_140C8FC50 tBound;                 // 0x08
};

__forceinline void CopyBound_140C8FC50(Bound_140C8FC50* pTo, const Bound_140C8FC50* pFrom)
{
    new (&pTo->tHead) String_000000014005D040(pFrom->tHead);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Constructor from the bound values: copies the head, count and two pointers, then sets the final vtable.
// 0x0000000140C8FC50
Event140C8FC50* sub_0000000140C8FC50(Event140C8FC50* pEvent, const Bound_140C8FC50* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_140C8FC50(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416AEDE0;
    return pEvent;
}
