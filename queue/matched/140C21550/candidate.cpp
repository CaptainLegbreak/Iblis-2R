// iblis: std:c++17
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178D438[];   // 0x000000014178D438

struct Layout_140C21550
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140C21550
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Layout_140C21550 GetLayout() const;
    virtual void Slot3();
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_140BB4BD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Erased_140C21550
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

struct Bound_140C21550
{
    Erased_140C21550 tValue;                // 0x00
    void* pTail;                            // 0x28
};

struct Event140C21550
{
    void** pVTable;                         // 0x00
    Bound_140C21550 tBound;                 // 0x08
};

__forceinline void CopyErased_140C21550(Erased_140C21550* pTo, const Erased_140C21550* pFrom)
{
    pTo->nTagged = 1;
    const IErased_140C21550* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_140C21550*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_140C21550*)pFrom;
    if (!pObject)
        return;
    const Layout_140C21550 tLayout = pObject->GetLayout();
    const unsigned long long nSize = tLayout.nSize;
    void* pWhere;
    if (tLayout.bInline && nSize <= sizeof(Erased_140C21550) && tLayout.nAlign <= 8)
        pWhere = pTo;
    else
    {
        pWhere = ((IAllocator_140BB4BD0*)sub_0000000140BB4BD0())->Alloc(nSize, 0x10);
        if (pWhere != pTo)
            pTo->nTagged = (unsigned long long)pWhere | 1;
    }
    pObject->CloneInto(pWhere);
}

__forceinline void CopyBound_140C21550(Bound_140C21550* pTo, const Bound_140C21550* pFrom)
{
    CopyErased_140C21550(&pTo->tValue, &pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: clones the type-erased value, inline when it fits in the buffer, otherwise into memory from the default allocator, copies a pointer, then sets the final vtable.
// 0x0000000140C21550
Event140C21550* sub_0000000140C21550(const Event140C21550* pThis, Event140C21550* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C21550(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_000000014178D438;
    return pWhere;
}
