// iblis: std:c++17
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_00000001417923D8[];   // 0x00000001417923D8

struct Layout_140C7BD90
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140C7BD90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Layout_140C7BD90 GetLayout() const;
    virtual void Slot3();
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Erased_140C7BD90
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

struct Event140C7BD90
{
    void** pVTable;                         // 0x00
    Erased_140C7BD90 tValue;                // 0x08
};

__forceinline void CopyErased_140C7BD90(Erased_140C7BD90* pTo, const Erased_140C7BD90* pFrom)
{
    pTo->nTagged = 1;
    const IErased_140C7BD90* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_140C7BD90*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_140C7BD90*)pFrom;
    if (pObject) {
        const Layout_140C7BD90 tLayout = pObject->GetLayout();
        const unsigned long long nSize = tLayout.nSize;
        void* pWhere;
        if (tLayout.bInline && nSize <= sizeof(Erased_140C7BD90) && tLayout.nAlign <= 8)
            pWhere = pTo;
        else
        {
            pWhere = sub_0000000140BB4BD0()->Alloc(nSize, 0x10);
            if (pWhere != pTo)
                pTo->nTagged = (unsigned long long)pWhere | 1;
        }
        pObject->CloneInto(pWhere);
    } return;
}

// Copies the callable into pWhere: clones the type-erased value, inline when it fits in the buffer, otherwise into memory from the default allocator, then sets the final vtable.
// 0x0000000140C7BD90
Event140C7BD90* sub_0000000140C7BD90(const Event140C7BD90* pThis, Event140C7BD90* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyErased_140C7BD90(&pWhere->tValue, &pThis->tValue);
    pWhere->pVTable = (void**)g_00000001417923D8;
    return pWhere;
}
