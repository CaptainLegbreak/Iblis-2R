// iblis: std:c++17
struct Layout_1405E82B0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IErased_1405E82B0
{
    virtual ~IErased_1405E82B0();
    virtual void Slot1();
    virtual Layout_1405E82B0 GetLayout() const;
    virtual void MoveInto(void* pWhere);
    virtual void CloneInto(void* pWhere) const;
};

struct IAllocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A type-erased value with 0x28 bytes of inline storage; word 0 is the inline object's vtable or a heap pointer
// tagged with bit 0.
struct Erased_1405E82B0
{
    unsigned long long nTagged;             // 0x00
    char aBuffer[0x28 - 0x08];
};
struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pValue);   // 0x000000014005EF70

__forceinline IErased_1405E82B0* GetErased_1405E82B0(Erased_1405E82B0* pValue)
{
    if (*(const unsigned char*)&pValue->nTagged & 1)
        return (IErased_1405E82B0*)(pValue->nTagged & ~1ULL);
    return (IErased_1405E82B0*)pValue;
}

__forceinline void DestroyErased_1405E82B0(Erased_1405E82B0* pValue)
{
    IErased_1405E82B0* pObject = GetErased_1405E82B0(pValue);
    if (pObject)
    {
        pObject->~IErased_1405E82B0();
        sub_000000014005EF70((Tagged14005F1C0*)pValue);
    }
}

struct Owner_1405E82B0
{
    char unk000[0x178];
    Erased_1405E82B0 tCallback;             // 0x178
};

// Replaces the owner's callback with a copy of tNew (cloned inline when it fits, else on the heap), then destroys
// tNew, which was passed by value.
// 0x00000001405E82B0
void sub_00000001405E82B0(Owner_1405E82B0* pOwner, Erased_1405E82B0* pNew)
{
    Erased_1405E82B0* pTo = &pOwner->tCallback;
    if (pNew != pTo)
    {
        DestroyErased_1405E82B0(pTo);
        IErased_1405E82B0* pObject = GetErased_1405E82B0(pNew);
        if (pObject)
        {
            const Layout_1405E82B0 tLayout = pObject->GetLayout();
            const unsigned long long nSize = tLayout.nSize;
            void* pWhere;
            if (tLayout.bInline && nSize <= sizeof(Erased_1405E82B0) && tLayout.nAlign <= 8)
                pWhere = pTo;
            else
            {
                pWhere = ((IAllocator_140B3AC60*)sub_0000000140B3AC60())->Alloc(nSize, 0x10);
                if (pWhere != pTo)
                    pTo->nTagged = (unsigned long long)pWhere | 1;
            }
            pObject->CloneInto(pWhere);
        }
    }
    DestroyErased_1405E82B0(pNew);
}
