// iblis: std:c++17
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416D12F0[];   // 0x00000001416D12F0

struct Layout_141088840
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_141088840
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Layout_141088840 GetLayout() const;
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

struct Erased_141088840
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

struct Event141088840
{
    void** pVTable;                         // 0x00
    Erased_141088840 tValue;                // 0x08
};

__forceinline void CopyErased_141088840(Erased_141088840* pTo, const Erased_141088840* pFrom)
{
    pTo->nTagged = 1;
    const IErased_141088840* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_141088840*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_141088840*)pFrom;
    if (!pObject)
        return;
    const Layout_141088840 tLayout = pObject->GetLayout();
    const unsigned long long nSize = tLayout.nSize;
    void* pWhere;
    if (tLayout.bInline && nSize <= sizeof(Erased_141088840) && tLayout.nAlign <= 8)
        pWhere = pTo;
    else
    {
        pWhere = ((IAllocator_140B3AC60*)sub_0000000140B3AC60())->Alloc(nSize, 0x10);
        if (pWhere != pTo)
            pTo->nTagged = (unsigned long long)pWhere | 1;
    }
    pObject->CloneInto(pWhere);
}

// Copies the callable into pWhere: clones the type-erased value, inline when it fits in the buffer, otherwise into memory from the default allocator, then sets the final vtable.
// 0x0000000141088840
Event141088840* sub_0000000141088840(const Event141088840* pThis, Event141088840* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyErased_141088840(&pWhere->tValue, &pThis->tValue);
    pWhere->pVTable = ((void**)g_00000001416D12F0);
    return pWhere;
}
