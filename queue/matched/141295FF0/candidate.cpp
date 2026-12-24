struct Handler_141295FF0
{
    virtual void Slot0();
    virtual void Handle(void* pArg);
};

union Slot_141295FF0
{
    unsigned long long nBits;
    unsigned char nTag;
};

struct Info_141295FF0
{
    char aUnk000[0x150];
    Slot_141295FF0 slot;   // 0x150
};

struct Entry_141295FF0
{
    char aUnk000[0x30];
    Info_141295FF0* pInfo;   // 0x30
};

struct Found_141295FF0
{
    Entry_141295FF0* pEntry;
    unsigned long long nIndex;
    unsigned long long nHash;
};

struct Map_141295FF0
{
    Found_141295FF0 Find(void* pKey);   // 0x00000001400845E0
};

struct Owner_141295FF0
{
    char aUnk000[0x80];
    Map_141295FF0 map;   // 0x80
};

// 0x0000000141295FF0
bool sub_0000000141295FF0(Owner_141295FF0* pOwner, void* pKey, void* pArg)
{
    Found_141295FF0 found = pOwner->map.Find(pKey);
    if (!found.pEntry)
        return false;
    Slot_141295FF0* pSlot = &found.pEntry->pInfo->slot;
    Handler_141295FF0* pHandler = reinterpret_cast<Handler_141295FF0*>(pSlot);
    if (pSlot->nTag & 1)
        pHandler = reinterpret_cast<Handler_141295FF0*>(pSlot->nBits & ~1ull);
    pHandler->Handle(pArg);
    return true;
}
