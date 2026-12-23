// iblis: std:c++17
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D2968[];   // 0x00000001417D2968
extern void* g_00000001417BE630[];   // 0x00000001417BE630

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

struct IAllocator_140BB4BD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same registers; this unit names the structs it points to after what it reads in them

struct Erased_140C7BD90
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};

__forceinline void CopyErased_140C7BD90(Erased_140C7BD90* pTo, const Erased_140C7BD90* pFrom)
{
    pTo->nTagged = 1;
    const IErased_140C7BD90* pObject;
    if (*(const unsigned char*)&pFrom->nTagged & 1)
        pObject = (const IErased_140C7BD90*)(pFrom->nTagged & ~1ULL);
    else
        pObject = (const IErased_140C7BD90*)pFrom;
    if (!pObject)
        return;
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
}

struct Message_00000001411C3C30
{
    void MergeFrom(const Message_00000001411C3C30& from);   // 0x00000001411C3C30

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

struct Bound_1411032D0
{
    Erased_140C7BD90 tErased;               // 0x00
    Message_00000001411C3C30 tValue;                 // 0x28
    char unk0x70[0x80 - 0x70];
    void* pTail;                            // 0x80
};
struct Event1411032D0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1411032D0 tBound;                 // 0x10
};

__forceinline void CopyBound_1411032D0(Bound_1411032D0* pTo, const Bound_1411032D0* pFrom)
{
    CopyErased_140C7BD90(&pTo->tErased, &pFrom->tErased);
    Message_00000001411C3C30* pValue = &pTo->tValue;
    pValue->pVtable = reinterpret_cast<void**>((char*)g_00000001417D2968);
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
// 0x00000001411032D0
Event1411032D0* sub_00000001411032D0(const Event1411032D0* pThis, Event1411032D0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_1411032D0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BE630;
    return pWhere;
}
