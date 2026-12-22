// Gets the bounds of the referenced item: false when the reference is gone; when the owner asks for a refresh the
// bounds are read again first (false if that fails); then the stored bounds are copied out and true comes back.
struct Bounds_140D5D090
{
    int a[8];
};
int sub_0000000140D7FF60(void* hHandle, int* p0, int* p1, int* p2, int* p3, int* p4, int* p5, int* p6, int* p7);   // 0x0000000140D7FF60
struct Item_140D5D090
{
    void* hHandle;                          // 0x00
    char pad08[0x80 - 0x08];
    Bounds_140D5D090 tBounds;               // 0x80
};
struct RefCount_140D5D090
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
};
struct Reference_140D5D090
{
    void* p00;                              // 0x00
    RefCount_140D5D090* pRep;               // 0x08
    Item_140D5D090* pItem;                  // 0x10
};
struct Owner_140D5D090
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53();
    virtual bool NeedsRefresh();            // +0x1B0
};

inline bool Expired_140D5D090(const Reference_140D5D090* pRef)
{
    return pRef->pRep ? pRef->pRep->nUses == 0 : true;
}

// 0x0000000140D5D090
bool sub_0000000140D5D090(Owner_140D5D090* pOwner, Reference_140D5D090** ppRef, Bounds_140D5D090* pOut)
{
    if (!*ppRef || Expired_140D5D090(*ppRef))
        return false;
    Item_140D5D090* pItem = (*ppRef)->pItem;
    if (!pItem)
        return false;
    if (pOwner->NeedsRefresh())
    {
        Bounds_140D5D090 tBounds;
        if (sub_0000000140D7FF60(pItem->hHandle, &tBounds.a[0], &tBounds.a[1], &tBounds.a[2], &tBounds.a[3], &tBounds.a[4], &tBounds.a[5], &tBounds.a[6], &tBounds.a[7]))
            return false;
        pItem->tBounds = tBounds;
    }
    *pOut = pItem->tBounds;
    return true;
}
