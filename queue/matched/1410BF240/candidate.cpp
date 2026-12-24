// iblis: std:c++17
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8538[];   // 0x00000001416D8538

struct Layout_140C00470
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140C00470
{
    virtual ~IErased_140C00470();
    virtual void Slot1();
    virtual Layout_140C00470 GetLayout() const;
    virtual void MoveInto(void* pWhere);
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Erased_140C00470
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};
void sub_000000014005EF70(Erased_140C00470* pValue);   // 0x000000014005EF70
// iblis: differs called here on this unit\'s own type for the same tagged pointer

__forceinline IErased_140C00470* GetErased_140C00470(Erased_140C00470* pValue)
{
    if (*(const unsigned char*)&pValue->nTagged & 1)
        return (IErased_140C00470*)(pValue->nTagged & ~1ULL);
    return (IErased_140C00470*)pValue;
}

__forceinline void MoveErased_140C00470(Erased_140C00470* pTo, Erased_140C00470* pFrom)
{
    pTo->nTagged = 1;
    IErased_140C00470* pObject = GetErased_140C00470(pFrom);
    if (!pObject)
        return;
    const Layout_140C00470 tLayout = pObject->GetLayout();
    if (tLayout.bInline)
    {
        const unsigned long long nSize = tLayout.nSize;
        if ((nSize <= sizeof(Erased_140C00470) && tLayout.nAlign <= 8) || !(*(const unsigned char*)&pFrom->nTagged & 1))
        {
            void* pWhere;
            if (nSize <= sizeof(Erased_140C00470) && tLayout.nAlign <= 8)
                pWhere = pTo;
            else
            {
                pWhere = sub_0000000140B3AC60()->Alloc(nSize, 0x10);
                if (pWhere != pTo)
                    pTo->nTagged = (unsigned long long)pWhere | 1;
            }
            pObject->MoveInto(pWhere);
            IErased_140C00470* pOld = GetErased_140C00470(pFrom);
            if (pOld)
            {
                pOld->~IErased_140C00470();
                sub_000000014005EF70(pFrom);
            }
            return;
        }
    }
    pTo->nTagged = (unsigned long long)GetErased_140C00470(pFrom) | 1;
    pFrom->nTagged = 1;
}

struct Bound_1410BF240
{
    Erased_140C00470 tErased;               // 0x00
    char unk0x28[0x40 - 0x28];
    void* pTail;                            // 0x40
};
__forceinline void MoveBound_1410BF240(Bound_1410BF240* pTo, Bound_1410BF240* pFrom)
{
    MoveErased_140C00470(&pTo->tErased, &pFrom->tErased);
    pTo->pTail = pFrom->pTail;
}

struct Source_1410BF240
{
    unsigned long long nId;                 // 0x00
    Bound_1410BF240 tBound;                 // 0x08
};
struct Event1410BF240
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410BF240 tBound;                 // 0x10
};

// Constructor that moves from the source: the id, the type-erased value (taking over heap storage, or moving into the buffer or new memory from the default allocator and destroying the old one) and a pointer, then sets the final vtable.
// 0x00000001410BF240
Event1410BF240* sub_00000001410BF240(Event1410BF240* pEvent, Source_1410BF240* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    MoveBound_1410BF240(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D8538;
    return pEvent;
}
