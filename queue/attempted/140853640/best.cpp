struct Layout_140853640
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140853640
{
    virtual ~IErased_140853640();
    virtual void Slot1();
    virtual Layout_140853640 GetLayout() const;
    virtual void MoveInto(void* pWhere);
};

struct IAllocator_140BB4BD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A type-erased value with 0x108 bytes of inline storage; word 0 is the inline object's vtable or a heap pointer
// tagged with bit 0.
struct Erased_140853640
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x108 - 0x08];
};
void sub_000000014005F1C0(Erased_140853640* pValue);   // 0x000000014005F1C0

__forceinline IErased_140853640* GetErased_140853640(Erased_140853640* pValue)
{
    if (*(const unsigned char*)&pValue->nTagged & 1)
        return (IErased_140853640*)(pValue->nTagged & ~1ULL);
    return (IErased_140853640*)pValue;
}

// Moves the erased value from pFrom into pTo: an inline-movable object is moved into pTo's buffer when it fits
// (otherwise into a new heap block) and the old one destroyed; anything else just has its heap pointer handed over.
// 0x0000000140853640
Erased_140853640* sub_0000000140853640(Erased_140853640* pTo, Erased_140853640* pFrom)
{
    IErased_140853640* pObject = GetErased_140853640(pFrom);
    if (!pObject)
        return pTo;
    const Layout_140853640 tLayout = pObject->GetLayout();
    const unsigned long long nSize = tLayout.nSize;
    const unsigned long long nAlign = tLayout.nAlign;
    if (tLayout.bInline && ((nSize <= sizeof(Erased_140853640) && nAlign <= 8) || !(*(const unsigned char*)&pFrom->nTagged & 1)))
    {
        void* pWhere;
        if (nSize <= sizeof(Erased_140853640) && nAlign <= 8)
            pWhere = pTo;
        else
        {
            IAllocator_140BB4BD0* pAllocator = sub_0000000140BB4BD0();
            typedef void* (*AllocFn)(IAllocator_140BB4BD0*, unsigned long long, unsigned long long);
            AllocFn pfnAlloc = (*reinterpret_cast<AllocFn* const*>(pAllocator))[1];
            pWhere = pfnAlloc(pAllocator, nSize, 0x10);
            if (pWhere != pTo)
                pTo->nTagged = (unsigned long long)pWhere | 1;
        }
        pObject->MoveInto(pWhere);
        IErased_140853640* pOld = GetErased_140853640(pFrom);
        if (pOld)
        {
            pOld->~IErased_140853640();
            sub_000000014005F1C0(pFrom);
        }
    }
    else
    {
        pTo->nTagged = (unsigned long long)GetErased_140853640(pFrom) | 1;
        pFrom->nTagged = 1;
    }
    return pTo;
}
