unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BF9E0[];   // 0x00000001417BF9E0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_14111DB70
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_1410F4EE0 tValue;                 // 0x28
    void* pTail;                            // 0x48
};
struct Source_14111DB70
{
    unsigned long long nId;                 // 0x00
    Bound_14111DB70 tBound;                 // 0x08
};
struct Event14111DB70
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14111DB70 tBound;                 // 0x10
};

__forceinline void CopyBound_14111DB70(Bound_14111DB70* pTo, const Bound_14111DB70* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the count, the held value and a pointer, then sets the final vtable.
// 0x000000014111DB70
Event14111DB70* sub_000000014111DB70(Event14111DB70* pEvent, const Source_14111DB70* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_14111DB70(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BF9E0;
    return pEvent;
}
