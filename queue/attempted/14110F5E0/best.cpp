extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417BEDD8[];   // 0x00000001417BEDD8

#pragma pack(push, 4)
struct Object_00000001410F4E20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)

void sub_00000001411765B0(Object_00000001410F4E20* pThis, const Object_00000001410F4E20* pOther);   // 0x00000001411765B0

struct Value_14119D330
{
    void Assign(const Value_14119D330* pOther);   // 0x000000014119D330

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14110F5E0
{
    unsigned long long nId;                 // 0x00
    Object_00000001410F4E20 tObject;        // 0x08
    char unk0x2C[0x30 - 0x2C];
    Value_14119D330 tValue;                 // 0x30
};
struct Event14110F5E0
{
    void** pVTable;                         // 0x00
    Bound_14110F5E0 tBound;                 // 0x08
};

__forceinline void CopyBound_14110F5E0(Bound_14110F5E0* pTo, const Bound_14110F5E0* pFrom)
{
    pTo->nId = pFrom->nId;
    Object_00000001410F4E20* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    memset(&pObject->nCount, 0, sizeof(pObject->nCount));
    sub_00000001411765B0(pObject, &pFrom->tObject);
    Value_14119D330* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CE390;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->Assign(&pFrom->tValue);
}

// Constructor from the bound values: copies the id, the object and the held value, then sets the final vtable.
// 0x000000014110F5E0
Event14110F5E0* sub_000000014110F5E0(Event14110F5E0* pEvent, const Bound_14110F5E0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14110F5E0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BEDD8;
    return pEvent;
}
