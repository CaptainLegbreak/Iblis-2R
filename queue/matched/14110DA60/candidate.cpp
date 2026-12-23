extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_00000001417CE390[];   // 0x00000001417CE390
// iblis: differs this unit declares it on its own view of the same types
extern void* g_00000001417BEDD8[];   // 0x00000001417BEDD8

#pragma pack(push, 4)
struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0

    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* internal_metadata;   // 0x08
    int has_bits;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct Message_000000014119D330
{
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330

    void** pVtable;                         // 0x00
    void* internal_metadata;                              // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14110DA60
{
    unsigned long long nId;                 // 0x00
    Message_00000001411765B0 tObject;        // 0x08
    char unk0x2C[0x30 - 0x2C];
    Message_000000014119D330 tValue;                 // 0x30
};
struct Event14110DA60
{
    void** pVTable;                         // 0x00
    Bound_14110DA60 tBound;                 // 0x08
};

__forceinline void CopyBound_14110DA60(Bound_14110DA60* pTo, const Bound_14110DA60* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001411765B0* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->internal_metadata = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    memset(&pObject->has_bits, 0, sizeof(pObject->has_bits));
    pObject->MergeFrom(pFrom->tObject);
    Message_000000014119D330* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001417CE390;
    pValue->internal_metadata = nullptr;
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(pValue->p10) volatile*)&pValue->p10 = nullptr;
    pValue->f_18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(pFrom->tValue);
}

// Copies the callable into pWhere: the id, the object and the held value.
// 0x000000014110DA60
Event14110DA60* sub_000000014110DA60(const Event14110DA60* pThis, Event14110DA60* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_14110DA60(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BEDD8;
    return pWhere;
}
