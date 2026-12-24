// iblis: std:c++17
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169FF68[];   // 0x000000014169FF68

struct Layout_140BA6880
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140BA6880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Layout_140BA6880 GetLayout() const;
    virtual void Slot3();
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Erased_140BA6880
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

struct Bound_140BA6880
{
    Erased_140BA6880 tValue;                // 0x00
    void* pTail;                            // 0x28
};

struct Event140BA6880
{
    void** pVTable;                         // 0x00
    Bound_140BA6880 tBound;                 // 0x08
};

__forceinline void CopyErased_140BA6880(Erased_140BA6880* pTo, const Erased_140BA6880* pFrom)
{
    pTo->nTagged = 1;
    const IErased_140BA6880* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_140BA6880*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_140BA6880*)pFrom;
    if (!pObject)
        return;
    const Layout_140BA6880 tLayout = pObject->GetLayout();
    const unsigned long long nSize = tLayout.nSize;
    void* pWhere;
    if (tLayout.bInline && nSize <= sizeof(Erased_140BA6880) && tLayout.nAlign <= 8)
        pWhere = pTo;
    else
    {
        pWhere = ((IAllocator_140B3AC60*)sub_0000000140B3AC60())->Alloc(nSize, 0x10);
        if (pWhere != pTo)
            pTo->nTagged = (unsigned long long)pWhere | 1;
    }
    pObject->CloneInto(pWhere);
}

__forceinline void CopyBound_140BA6880(Bound_140BA6880* pTo, const Bound_140BA6880* pFrom)
{
    CopyErased_140BA6880(&pTo->tValue, &pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: clones the type-erased value, inline when it fits in the buffer, otherwise into memory from the default allocator, copies a pointer, then sets the final vtable.
// 0x0000000140BA6880
Event140BA6880* sub_0000000140BA6880(const Event140BA6880* pThis, Event140BA6880* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BA6880(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_000000014169FF68;
    return pWhere;
}
