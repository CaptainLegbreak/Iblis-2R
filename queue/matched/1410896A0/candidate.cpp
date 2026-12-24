extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern void* g_00000001416D16B0[];   // 0x00000001416D16B0

#pragma pack(push, 4)
struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100

    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* internal_metadata;   // 0x08
    int has_bits;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct Message_0000000141118C70
{
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70

    void** pVtable;                         // 0x00
    void* internal_metadata;                              // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_1410896A0
{
    unsigned long long nId;                 // 0x00
    Message_00000001410F2100 tObject;        // 0x08
    char unk0x2C[0x30 - 0x2C];
    Message_0000000141118C70 tValue;                 // 0x30
};
struct Event1410896A0
{
    void** pVTable;                         // 0x00
    Bound_1410896A0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410896A0(Bound_1410896A0* pTo, const Bound_1410896A0* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->internal_metadata = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    memset(&pObject->has_bits, 0, sizeof(pObject->has_bits));
    pObject->MergeFrom(pFrom->tObject);
    Message_0000000141118C70* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416E0F88;
    pValue->internal_metadata = nullptr;
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(pValue->p10) volatile*)&pValue->p10 = nullptr;
    pValue->f_18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(pFrom->tValue);
}

// Copies the callable into pWhere: the id, the object and the held value.
// 0x00000001410896A0
Event1410896A0* sub_00000001410896A0(const Event1410896A0* pThis, Event1410896A0* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_1410896A0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D16B0;
    return pWhere;
}
