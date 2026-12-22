// iblis: std:c++17
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C5B40[];   // 0x00000001417C5B40

struct Layout_140C7BD90
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140C7BD90
{
    virtual ~IErased_140C7BD90();
    virtual void Slot1();
    virtual Layout_140C7BD90 GetLayout() const;
    virtual void MoveInto(void* pWhere);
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
void sub_000000014005F1C0(Erased_140C7BD90* pValue);   // 0x000000014005F1C0
// iblis: differs called here on this unit\'s own type for the same tagged pointer

__forceinline IErased_140C7BD90* GetErased_140C7BD90(Erased_140C7BD90* pValue)
{
    if (*(const unsigned char*)&pValue->nTagged & 1)
        return (IErased_140C7BD90*)(pValue->nTagged & ~1ULL);
    return (IErased_140C7BD90*)pValue;
}

__forceinline void MoveErased_140C7BD90(Erased_140C7BD90* pTo, Erased_140C7BD90* pFrom)
{
    pTo->nTagged = 1;
    IErased_140C7BD90* pObject = GetErased_140C7BD90(pFrom);
    if (!pObject)
        return;
    const Layout_140C7BD90 tLayout = pObject->GetLayout();
    if (tLayout.bInline)
    {
        const unsigned long long nSize = tLayout.nSize;
        if ((nSize <= sizeof(Erased_140C7BD90) && tLayout.nAlign <= 8) || !(*(const unsigned char*)&pFrom->nTagged & 1))
        {
            void* pWhere;
            if (nSize <= sizeof(Erased_140C7BD90) && tLayout.nAlign <= 8)
                pWhere = pTo;
            else
            {
                pWhere = sub_0000000140BB4BD0()->Alloc(nSize, 0x10);
                if (pWhere != pTo)
                    pTo->nTagged = (unsigned long long)pWhere | 1;
            }
            pObject->MoveInto(pWhere);
            IErased_140C7BD90* pOld = GetErased_140C7BD90(pFrom);
            if (pOld)
            {
                pOld->~IErased_140C7BD90();
                sub_000000014005F1C0(pFrom);
            }
            return;
        }
    }
    pTo->nTagged = (unsigned long long)GetErased_140C7BD90(pFrom) | 1;
    pFrom->nTagged = 1;
}

struct Bound_141143880
{
    Erased_140C7BD90 tErased;               // 0x00
    char unk0x28[0x40 - 0x28];
    void* pTail;                            // 0x40
};
__forceinline void MoveBound_141143880(Bound_141143880* pTo, Bound_141143880* pFrom)
{
    MoveErased_140C7BD90(&pTo->tErased, &pFrom->tErased);
    pTo->pTail = pFrom->pTail;
}

struct Source_141143880
{
    unsigned long long nId;                 // 0x00
    Bound_141143880 tBound;                 // 0x08
};
struct Event141143880
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141143880 tBound;                 // 0x10
};

// Constructor that moves from the source: the id, the type-erased value (taking over heap storage, or moving into the buffer or new memory from the default allocator and destroying the old one) and a pointer, then sets the final vtable.
// 0x0000000141143880
Event141143880* sub_0000000141143880(Event141143880* pEvent, Source_141143880* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    MoveBound_141143880(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417C5B40;
    return pEvent;
}
