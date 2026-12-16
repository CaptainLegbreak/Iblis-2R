struct Handler_14131C650
{
    virtual void Slot0();
    virtual void Handle(void* pArg, const bool& bFlag, const bool& bOther);
};

union Slot_14131C650
{
    unsigned long long nBits;
    unsigned char nTag;
};

struct Info_14131C650
{
    char aUnk000[0x128];
    Slot_14131C650 slot;   // 0x128
};

struct Entry_14131C650
{
    char aUnk000[0x30];
    Info_14131C650* pInfo;   // 0x30
};

struct Found_14131C650
{
    Entry_14131C650* pEntry;
    unsigned long long nIndex;
    unsigned long long nHash;
};

struct Map_14131C650
{
    Found_14131C650 Find(void* pKey);   // 0x0000000140095180
};

struct Owner_14131C650
{
    char aUnk000[0x80];
    Map_14131C650 map;   // 0x80
};

// 0x000000014131C650
bool sub_000000014131C650(Owner_14131C650* pOwner, void* pKey, void* pArg, bool bFlag)
{
    Found_14131C650 found = pOwner->map.Find(pKey);
    if (!found.pEntry)
        return false;
    Slot_14131C650* pSlot = &found.pEntry->pInfo->slot;
    bool bOther = false;
    bool bCopy = bFlag;
    Handler_14131C650* pHandler = reinterpret_cast<Handler_14131C650*>(pSlot);
    if (pSlot->nTag & 1)
        pHandler = reinterpret_cast<Handler_14131C650*>(pSlot->nBits & ~1ull);
    pHandler->Handle(pArg, bCopy, bOther);
    return true;
}
