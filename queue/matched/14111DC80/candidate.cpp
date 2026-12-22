extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BF3A0[];   // 0x00000001417BF3A0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_14111DC80
{
    Value_1410F4EE0 tValue;                 // 0x00
    char unk0x20[0x28 - 0x20];
    void* pTail;                            // 0x28
};
struct Source14111DC80
{
    unsigned long long nId;                 // 0x00
    Bound_14111DC80 tBound;                 // 0x08
};
struct Event14111DC80
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14111DC80 tBound;                 // 0x10
};

__forceinline void CopyBound_14111DC80(Bound_14111DC80* pTo, const Bound_14111DC80* pFrom)
{
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound held value and tail pointer, then sets the final vtable.
// 0x000000014111DC80
Event14111DC80* sub_000000014111DC80(Event14111DC80* pEvent, const Source14111DC80* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_14111DC80(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BF3A0;
    return pEvent;
}
