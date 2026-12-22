struct Owner_1409809B0;
struct Target_140980580
{
    void* pItem;                            // 0x00
    char pad08[0xA8];

    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};
struct Object_14088B570;
void sub_000000014088B570(void* pUnused, Object_14088B570* pObject);   // 0x000000014088B570
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40

struct Targets_140991260
{
    Target_140980580* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Target_140980580* begin() const { return pData; }
    Target_140980580* end() const { return pData + nCount; }
    __forceinline void Clear()
    {
        for (Target_140980580& t : *this)
            sub_0000000140855A40(reinterpret_cast<Object_00000001409A2FA0*>(&t));
        nCount = 0;
    }
};

struct Context_140991260
{
    char pad000[0x348];
    char aReleased[8];                      // 0x348
};

struct Object_140991260
{
    char pad000[0x80];
    Targets_140991260 tFirst;               // 0x080
    void* p90;
    Target_140980580 t98;                   // 0x098
    Target_140980580 t148;                  // 0x148
    Targets_140991260 tSecond;              // 0x1F8
    char pad208[0x4C0 - 0x208];
    Object_14088B570* pOwned;               // 0x4C0
};

// Lets go of the object's targets: the owned one, the two in place, and both lists.
// 0x0000000140991260
void sub_0000000140991260(Object_140991260* pThis, Context_140991260* pContext)
{
    Object_14088B570* const pOld = pThis->pOwned;
    pThis->pOwned = nullptr;
    if (pOld)
        sub_000000014088B570(pThis, pOld);
    Owner_1409809B0* const pOwner = reinterpret_cast<Owner_1409809B0*>(pContext->aReleased);
    pThis->t98.sub_0000000140980580(pOwner);
    if (pThis->t148.pItem)
        pThis->t148.sub_0000000140980580(pOwner);
    for (Target_140980580& t : pThis->tFirst)
        t.sub_0000000140980580(pOwner);
    pThis->tFirst.Clear();
    for (Target_140980580& t : pThis->tSecond)
        t.sub_0000000140980580(pOwner);
    pThis->tSecond.Clear();
}
