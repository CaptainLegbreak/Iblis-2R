struct Handler_14131C5A0
{
    virtual void Slot0();
    virtual void Handle(void* pArg);
};

union Slot_14131C5A0
{
    unsigned long long nBits;
    unsigned char nTag;
};

struct Info_14131C5A0
{
    char aUnk000[0x150];
    Slot_14131C5A0 slot;   // 0x150
};

struct Entry_14131C5A0
{
    char aUnk000[0x30];
    Info_14131C5A0* pInfo;   // 0x30
};

struct Found_14131C5A0
{
    Entry_14131C5A0* pEntry;
    unsigned long long nIndex;
    unsigned long long nHash;
};

struct Map_14131C5A0
{
    Found_14131C5A0 Find(void* pKey);   // 0x0000000140095180
};

struct Owner_14131C5A0
{
    char aUnk000[0x80];
    Map_14131C5A0 map;   // 0x80
};

// 0x000000014131C5A0
bool sub_000000014131C5A0(Owner_14131C5A0* pOwner, void* pKey, void* pArg)
{
    Found_14131C5A0 found = pOwner->map.Find(pKey);
    if (!found.pEntry)
        return false;
    Slot_14131C5A0* pSlot = &found.pEntry->pInfo->slot;
    Handler_14131C5A0* pHandler = reinterpret_cast<Handler_14131C5A0*>(pSlot);
    if (pSlot->nTag & 1)
        pHandler = reinterpret_cast<Handler_14131C5A0*>(pSlot->nBits & ~1ull);
    pHandler->Handle(pArg);
    return true;
}
