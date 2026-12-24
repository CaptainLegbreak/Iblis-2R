struct Owner_14090DE10;
struct Target_14090D9E0
{
    void* pItem;                            // 0x00
    char pad08[0xA8];

    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};
struct Object_14081A170;
void sub_000000014081A170(void* pUnused, Object_14081A170* pObject);   // 0x000000014081A170
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890

struct Targets_14091E690
{
    Target_14090D9E0* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Target_14090D9E0* begin() const { return pData; }
    Target_14090D9E0* end() const { return pData + nCount; }
    __forceinline void Clear()
    {
        for (Target_14090D9E0& t : *this)
            sub_00000001407E4890(reinterpret_cast<Object_0000000140930360*>(&t));
        nCount = 0;
    }
};

struct Context_14091E690
{
    char pad000[0x348];
    char aReleased[8];                      // 0x348
};

struct Object_14091E690
{
    char pad000[0x80];
    Targets_14091E690 tFirst;               // 0x080
    void* p90;
    Target_14090D9E0 t98;                   // 0x098
    Target_14090D9E0 t148;                  // 0x148
    Targets_14091E690 tSecond;              // 0x1F8
    char pad208[0x4C0 - 0x208];
    Object_14081A170* pOwned;               // 0x4C0
};

// Lets go of the object's targets: the owned one, the two in place, and both lists.
// 0x000000014091E690
void sub_000000014091E690(Object_14091E690* pThis, Context_14091E690* pContext)
{
    Object_14081A170* const pOld = pThis->pOwned;
    pThis->pOwned = nullptr;
    if (pOld)
        sub_000000014081A170(pThis, pOld);
    Owner_14090DE10* const pOwner = reinterpret_cast<Owner_14090DE10*>(pContext->aReleased);
    pThis->t98.sub_000000014090D9E0(pOwner);
    if (pThis->t148.pItem)
        pThis->t148.sub_000000014090D9E0(pOwner);
    for (Target_14090D9E0& t : pThis->tFirst)
        t.sub_000000014090D9E0(pOwner);
    pThis->tFirst.Clear();
    for (Target_14090D9E0& t : pThis->tSecond)
        t.sub_000000014090D9E0(pOwner);
    pThis->tSecond.Clear();
}
