extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_0000000141790910[];   // 0x0000000141790910

#pragma pack(push, 4)
struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct Bound_140C6BFA0
{
    Message_00000001411765B0 tObject;        // 0x00
    char unk0x24[0x28 - 0x24];
    void* pTail;                            // 0x28
};
struct Event140C6BFA0
{
    void** pVTable;                         // 0x00
    Bound_140C6BFA0 tBound;                 // 0x08
};

__forceinline void CopyBound_140C6BFA0(Bound_140C6BFA0* pTo, const Bound_140C6BFA0* pFrom)
{
    Message_00000001411765B0* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001411765B0*)(&pFrom->tObject));
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: the object starts empty and is copied from the source's, then the tail pointer.
// 0x0000000140C6BFA0
Event140C6BFA0* sub_0000000140C6BFA0(Event140C6BFA0* pEvent, const Bound_140C6BFA0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_140C6BFA0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141790910;
    return pEvent;
}
