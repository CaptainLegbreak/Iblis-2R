extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_0000000141790A00[];   // 0x0000000141790A00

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

struct Bound_140C6C100
{
    unsigned long long nId;                 // 0x00
    char bFlag;                             // 0x08
    char unk0x09[7];
    Object_00000001410F4E20 tObject;        // 0x10
    char unk0x34[0x38 - 0x34];
    void* pTail;                            // 0x38
};
struct Event140C6C100
{
    void** pVTable;                         // 0x00
    Bound_140C6C100 tBound;                 // 0x08
};

__forceinline void CopyBound_140C6C100(Bound_140C6C100* pTo, const Bound_140C6C100* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->bFlag = pFrom->bFlag;
    Object_00000001410F4E20* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    sub_00000001411765B0(pObject, &pFrom->tObject);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, a flag byte, the object (starting empty) and a pointer, then sets the final vtable.
// 0x0000000140C6C100
Event140C6C100* sub_0000000140C6C100(Event140C6C100* pEvent, const Bound_140C6C100* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_140C6C100(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141790A00;
    return pEvent;
}
