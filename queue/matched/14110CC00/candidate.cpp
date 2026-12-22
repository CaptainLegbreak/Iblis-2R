// iblis: std:c++17
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_00000001417BEC88[];   // 0x00000001417BEC88

struct Layout_14110CC00
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_14110CC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Layout_14110CC00 GetLayout() const;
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

struct Erased_14110CC00
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

struct Event14110CC00
{
    void** pVTable;                         // 0x00
    Erased_14110CC00 tValue;                // 0x08
};

__forceinline void CopyErased_14110CC00(Erased_14110CC00* pTo, const Erased_14110CC00* pFrom)
{
    pTo->nTagged = 1;
    const IErased_14110CC00* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_14110CC00*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_14110CC00*)pFrom;
    if (!pObject)
        return;
    const Layout_14110CC00 tLayout = pObject->GetLayout();
    const unsigned long long nSize = tLayout.nSize;
    void* pWhere;
    if (tLayout.bInline && nSize <= sizeof(Erased_14110CC00) && tLayout.nAlign <= 8)
        pWhere = pTo;
    else
    {
        pWhere = ((IAllocator_140BB4BD0*)sub_0000000140BB4BD0())->Alloc(nSize, 0x10);
        if (pWhere != pTo)
            pTo->nTagged = (unsigned long long)pWhere | 1;
    }
    pObject->CloneInto(pWhere);
}

// Copies the callable into pWhere: clones the type-erased value, inline when it fits in the buffer, otherwise into memory from the default allocator, then sets the final vtable.
// 0x000000014110CC00
Event14110CC00* sub_000000014110CC00(const Event14110CC00* pThis, Event14110CC00* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyErased_14110CC00(&pWhere->tValue, &pThis->tValue);
    pWhere->pVTable = ((void**)g_00000001417BEC88);
    return pWhere;
}
