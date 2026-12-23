unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417E4070[];   // 0x00000001417E4070
extern void* g_00000001417BF3D0[];   // 0x00000001417BF3D0

struct Value_141242970
{
    void MergeFrom(const Value_141242970* pOther);   // 0x0000000141242970

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Bound_14111DC00
{
    Value_141242970 tValue;                 // 0x00
    unsigned long long nValue;              // 0x20
    char unk0x28[0x48 - 0x28];
    void* pTail;                            // 0x48
};
struct Event14111DC00
{
    void** pVTable;                         // 0x00
    Bound_14111DC00 tBound;                 // 0x08
};

__forceinline void CopyBound_14111DC00(Bound_14111DC00* pTo, const Bound_14111DC00* pFrom)
{
    Value_141242970* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001417E4070;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the held value, the count and a pointer, then sets the final vtable.
// 0x000000014111DC00
Event14111DC00* sub_000000014111DC00(Event14111DC00* pEvent, const Bound_14111DC00* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14111DC00(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BF3D0;
    return pEvent;
}
