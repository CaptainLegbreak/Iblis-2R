extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern void* g_00000001416D0878[];   // 0x00000001416D0878

struct Message_000000014119FAD0; // 0x000000014119FAD0
struct Value_14119FAD0
{
    void** pVtable;                         // 0x00
    void* pData;                            // 0x08
    volatile int nFlags;                    // 0x10  volatile keeps the retail store order: the tag is written before the flags
    int nFirst;                             // 0x14
    int nSecond;                            // 0x18
    int nThird;                             // 0x1C
    volatile unsigned int nTag;             // 0x20  'SUne'
};
struct Message_000000014119FAD0
{
    void MergeFrom(const Message_000000014119FAD0& from); // 0x000000014119FAD0
};


struct Bound_141076840
{
    unsigned long long nId;                 // 0x00
    unsigned long long nKey;                // 0x08
    Value_14119FAD0 tValue;                 // 0x10
    void* pTail;                            // 0x38
};
struct Event141076840
{
    void** pVTable;                         // 0x00
    Bound_141076840 tBound;                 // 0x08
};

__forceinline void CopyBound_141076840(Bound_141076840* pTo, const Bound_141076840* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->nKey = pFrom->nKey;
    Value_14119FAD0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F3A18;
    pValue->pData = nullptr;
    pValue->nFirst = 0;
    pValue->nSecond = 0;
    pValue->nThird = 0;
    pValue->nTag = 0x656E5553;
    pValue->nFlags = 0;
    reinterpret_cast<Message_000000014119FAD0*>(pValue)->MergeFrom(*reinterpret_cast<const Message_000000014119FAD0*>(&pFrom->tValue));
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id and key, the held value (starting empty with its tag) and a pointer, then sets the final vtable.
// 0x0000000141076840
Event141076840* sub_0000000141076840(Event141076840* pEvent, const Bound_141076840* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_141076840(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D0878;
    return pEvent;
}
