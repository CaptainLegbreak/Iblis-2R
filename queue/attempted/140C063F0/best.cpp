// Returns whether the item may be used: false when the component storage does not exist; otherwise looks up this
// type's component by its type id and, when the component is reserved, asks the reservation check (the result is
// inverted).
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

extern unsigned long long g_00000001418ADF78;   // 0x00000001418ADF78

struct Owner_140C063F0
{
    char unk0x00[0x20];
    char aReservations[8];                  // 0x20
};

struct Component_140C063F0
{
    char unk0x00[0x40];
    Owner_140C063F0* pOwner;                // 0x40
    char unk0x48[0x50 - 0x48];
    bool bReserved;                         // 0x50
};

struct Node_140C063F0
{
    Node_140C063F0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Component_140C063F0* pValue;            // 0x10
};

struct Storage_140C063F0
{
    char unk0x00[0x38];
    unsigned long long nBuckets;            // 0x38
    Node_140C063F0** ppBuckets;             // 0x40
    char unk0x48[0xAC - 0x48];
    int nSlot;                              // 0xAC

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    // The type is always registered, so the lookup does not check for a missing key.
    Component_140C063F0* Get(unsigned long long nKey) const
    {
        Node_140C063F0* pNode = ppBuckets[Hash(nKey) & (nBuckets - 1)];
        while (nKey != pNode->nKey)
            pNode = pNode->pNext;
        return pNode->pValue;
    }
};

struct RegistryView_140C063F0
{
    char unk0x000000[0x512B88];
    Storage_140C063F0* pStorage;            // 0x512B88
};

bool sub_00000001410D6C50(void* pReservations, void* pItem, int nSlot, const char* szKind);   // 0x00000001410D6C50

// 0x0000000140C063F0
bool sub_0000000140C063F0(void* pItem)
{
    Storage_140C063F0* pStorage = ((RegistryView_140C063F0*)sub_0000000140B8B7B0())->pStorage;
    if (!pStorage)
        return false;
    int nSlot = pStorage->nSlot;
    Component_140C063F0* pComponent = pStorage->Get(g_00000001418ADF78);
    bool bBlocked = pComponent->bReserved && sub_00000001410D6C50(pComponent->pOwner->aReservations, pItem, nSlot, "reserved");
    return !bBlocked;
}
