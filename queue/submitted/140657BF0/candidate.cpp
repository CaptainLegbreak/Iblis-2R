// iblis: std:c++17
struct Layout_140657BF0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_140657BF0
{
    virtual ~IErased_140657BF0();
    virtual void Slot1();
    virtual Layout_140657BF0 GetLayout() const;
    virtual void MoveInto(void* pWhere);
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_140BB4BD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A type-erased value with 0x28 bytes of inline storage; word 0 is the inline object's vtable or a heap pointer
// tagged with bit 0.
struct Erased_140657BF0
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};
struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pValue);   // 0x000000014005F1C0

__forceinline IErased_140657BF0* GetErased_140657BF0(Erased_140657BF0* pValue)
{
    if (*(const unsigned char*)&pValue->nTagged & 1)
        return (IErased_140657BF0*)(pValue->nTagged & ~1ULL);
    return (IErased_140657BF0*)pValue;
}

__forceinline void DestroyErased_140657BF0(Erased_140657BF0* pValue)
{
    IErased_140657BF0* pObject = GetErased_140657BF0(pValue);
    if (pObject)
    {
        pObject->~IErased_140657BF0();
        sub_000000014005F1C0((Tagged14005F1C0*)pValue);
    }
}

struct Owner_140657BF0
{
    char unk000[0x178];
    Erased_140657BF0 tCallback;             // 0x178
};

// Replaces the owner's callback with a copy of tNew (cloned inline when it fits, else on the heap), then destroys
// tNew, which was passed by value.
// 0x0000000140657BF0
void sub_0000000140657BF0(Owner_140657BF0* pOwner, Erased_140657BF0* pNew)
{
    Erased_140657BF0* pTo = &pOwner->tCallback;
    if (pNew != pTo)
    {
        DestroyErased_140657BF0(pTo);
        IErased_140657BF0* pObject = GetErased_140657BF0(pNew);
        if (pObject)
        {
            const Layout_140657BF0 tLayout = pObject->GetLayout();
            const unsigned long long nSize = tLayout.nSize;
            void* pWhere;
            if (tLayout.bInline && nSize <= sizeof(Erased_140657BF0) && tLayout.nAlign <= 8)
                pWhere = pTo;
            else
            {
                pWhere = ((IAllocator_140BB4BD0*)sub_0000000140BB4BD0())->Alloc(nSize, 0x10);
                if (pWhere != pTo)
                    pTo->nTagged = (unsigned long long)pWhere | 1;
            }
            pObject->CloneInto(pWhere);
        }
    }
    DestroyErased_140657BF0(pNew);
}
