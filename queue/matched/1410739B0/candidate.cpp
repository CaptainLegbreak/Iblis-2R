extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern void* g_00000001416D05D0[];   // 0x00000001416D05D0

struct Value_1410739B0
{
    void MergeFrom(const Value_1410739B0* pOther);   // 0x000000014119FAD0

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
    int n1C;
    unsigned int nMagic;
};

struct Bound_1410739B0
{
    Value_1410739B0 tValue;                 // 0x00
    char unk0x28[0x38 - 0x28];
    void* pTail;                            // 0x38
};
struct Source_1410739B0
{
    unsigned long long nId;                 // 0x00
    Bound_1410739B0 tBound;                 // 0x08
};
struct Event1410739B0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410739B0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410739B0(Bound_1410739B0* pTo, const Bound_1410739B0* pFrom)
{
    Value_1410739B0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F3A18;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->n1C = 0;
    // volatile keeps this store between its neighbours, as the original has it
    *(volatile unsigned int*)&pValue->nMagic = 0x656E5553;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound held value and tail pointer, then sets the final vtable.
// 0x00000001410739B0
Event1410739B0* sub_00000001410739B0(Event1410739B0* pEvent, const Source_1410739B0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_1410739B0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D05D0;
    return pEvent;
}
