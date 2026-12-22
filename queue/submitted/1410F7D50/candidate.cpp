extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDB80[];   // 0x00000001417BDB80

struct Value_1410F7D50
{
    void MergeFrom(const Value_1410F7D50* pOther);   // 0x0000000141224340

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
    int n1C;
    unsigned int nMagic;
};

struct Bound_1410F7D50
{
    Value_1410F7D50 tValue;                 // 0x00
    char unk0x28[0x38 - 0x28];
    void* pTail;                            // 0x38
};
struct Source_1410F7D50
{
    unsigned long long nId;                 // 0x00
    Bound_1410F7D50 tBound;                 // 0x08
};
struct Event1410F7D50
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410F7D50 tBound;                 // 0x10
};

__forceinline void CopyBound_1410F7D50(Bound_1410F7D50* pTo, const Bound_1410F7D50* pFrom)
{
    Value_1410F7D50* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E0FB0;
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
// 0x00000001410F7D50
Event1410F7D50* sub_00000001410F7D50(Event1410F7D50* pEvent, const Source_1410F7D50* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410F7D50(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BDB80;
    return pEvent;
}
