extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416D2300[];   // 0x00000001416D2300

#pragma pack(push, 4)
struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct Bound_1410995C0
{
    Message_00000001410F2100 tObject;        // 0x00
    char unk0x24[0x30 - 0x24];
    void* pTail;                            // 0x30
};
struct Source14111DCF0
{
    unsigned long long nId;                 // 0x00
    Bound_1410995C0 tBound;                 // 0x08
};
struct Event1410995C0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410995C0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410995C0(Bound_1410995C0* pTo, const Bound_1410995C0* pFrom)
{
    Message_00000001410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pFrom->tObject));
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound object (starting empty) and tail pointer, then sets the final vtable.
// 0x00000001410995C0
Event1410995C0* sub_00000001410995C0(Event1410995C0* pEvent, const Source14111DCF0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_1410995C0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2300;
    return pEvent;
}
