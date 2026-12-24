struct Handler_1412960A0
{
    virtual void Slot0();
    virtual void Handle(void* pArg, const bool& bFlag, const bool& bOther);
};

union Slot_1412960A0
{
    unsigned long long nBits;
    unsigned char nTag;
};

struct Info_1412960A0
{
    char aUnk000[0x128];
    Slot_1412960A0 slot;   // 0x128
};

struct Entry_1412960A0
{
    char aUnk000[0x30];
    Info_1412960A0* pInfo;   // 0x30
};

struct Found_1412960A0
{
    Entry_1412960A0* pEntry;
    unsigned long long nIndex;
    unsigned long long nHash;
};

struct Map_1412960A0
{
    Found_1412960A0 Find(void* pKey);   // 0x00000001400845E0
};

struct Owner_1412960A0
{
    char aUnk000[0x80];
    Map_1412960A0 map;   // 0x80
};

// 0x00000001412960A0
bool sub_00000001412960A0(Owner_1412960A0* pOwner, void* pKey, void* pArg, bool bFlag)
{
    Found_1412960A0 found = pOwner->map.Find(pKey);
    if (!found.pEntry)
        return false;
    Slot_1412960A0* pSlot = &found.pEntry->pInfo->slot;
    bool bOther = false;
    bool bCopy = bFlag;
    Handler_1412960A0* pHandler = reinterpret_cast<Handler_1412960A0*>(pSlot);
    if (pSlot->nTag & 1)
        pHandler = reinterpret_cast<Handler_1412960A0*>(pSlot->nBits & ~1ull);
    pHandler->Handle(pArg, bCopy, bOther);
    return true;
}
