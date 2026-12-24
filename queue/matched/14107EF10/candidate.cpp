// iblis: std:c++17
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416E5410[];   // 0x00000001416E5410
extern void* g_00000001416D1010[];   // 0x00000001416D1010

struct Layout_140C00470
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140C00470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Layout_140C00470 GetLayout() const;
    virtual void Slot3();
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140B3AC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same registers; this unit names the structs it points to after what it reads in them

struct Erased_140C00470
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

__forceinline void CopyErased_140C00470(Erased_140C00470* pTo, const Erased_140C00470* pFrom)
{
    pTo->nTagged = 1;
    const IErased_140C00470* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_140C00470*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_140C00470*)pFrom;
    if (!pObject)
        return;
    const Layout_140C00470 tLayout = pObject->GetLayout();
    const unsigned long long nSize = tLayout.nSize;
    void* pWhere;
    if (tLayout.bInline && nSize <= sizeof(Erased_140C00470) && tLayout.nAlign <= 8)
        pWhere = pTo;
    else
    {
        pWhere = sub_0000000140B3AC60()->Alloc(nSize, 0x10);
        if (pWhere != pTo)
            pTo->nTagged = (unsigned long long)pWhere | 1;
    }
    pObject->CloneInto(pWhere);
}

struct Message_000000014113F570
{
    void MergeFrom(const Message_000000014113F570& from);   // 0x000000014113F570

    void** pVtable;                         // 0x00
    void* internal_metadata;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
};

struct Bound_14107EF10
{
    Erased_140C00470 tErased;               // 0x00
    Message_000000014113F570 tValue;                 // 0x28
    char unk0x70[0x80 - 0x70];
    void* pTail;                            // 0x80
};
struct Event14107EF10
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14107EF10 tBound;                 // 0x10
};

__forceinline void CopyBound_14107EF10(Bound_14107EF10* pTo, const Bound_14107EF10* pFrom)
{
    CopyErased_140C00470(&pTo->tErased, &pFrom->tErased);
    Message_000000014113F570* pValue = &pTo->tValue;
    pValue->pVtable = reinterpret_cast<void**>((char*)g_00000001416E5410);
    pValue->internal_metadata = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p30 = nullptr;
    pValue->p38 = nullptr;
    pValue->n40 = 0;
    pValue->p10 = nullptr;
    pValue->MergeFrom(pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the id, the type-erased value (inline or in memory from the default allocator), the held value and a pointer, then sets the final vtable.
// 0x000000014107EF10
Event14107EF10* sub_000000014107EF10(const Event14107EF10* pThis, Event14107EF10* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_14107EF10(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D1010;
    return pWhere;
}
