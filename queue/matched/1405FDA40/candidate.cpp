enum class Entity : unsigned int {};
struct Id_1405FDA40
{
    int nType;                                  // 0x00
    int nId;                                    // 0x04
};
struct Component_14054BED0
{
    void* p00;                                  // 0x00
    Id_1405FDA40* pId;                          // 0x08
};
struct Registry_140580010;
Component_14054BED0* sub_000000014054BED0(Registry_140580010* pRegistry, Entity nEntity);   // 0x000000014054BED0
void* sub_00000001406DB100();   // 0x00000001406DB100

struct Node_1405FDA40
{
    Node_1405FDA40* pNext;                      // 0x00
    int nKey;                                   // 0x08
    int nValue;                                 // 0x0C
};

struct Map_1405FDA40
{
    unsigned long long nBuckets;                // 0x00
    Node_1405FDA40** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1405FDA40* Find(long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1405FDA40** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1405FDA40* pNode = *ppSlot; pNode && (int)nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Object_1405FDA40
{
    int nDefault;                               // 0x00
    int n04;                                    // 0x04
    Map_1405FDA40 tMap;                         // 0x08
};

struct Unit_1405FDA40
{
    char pad00[0xA8];
    Entity nEntity;                             // 0xA8
};

// The value kept for the unit's own id when it is of type 0, otherwise the default.
// 0x00000001405FDA40
int* sub_00000001405FDA40(Object_1405FDA40* pThis, Unit_1405FDA40** ppUnit)
{
    Registry_140580010* pRegistry = (Registry_140580010*)sub_00000001406DB100();
    Component_14054BED0* pComponent = sub_000000014054BED0(pRegistry, (*ppUnit)->nEntity);
    if (pComponent)
    {
        Id_1405FDA40* pId = pComponent->pId;
        if (pId && pId->nType == 0)
        {
            Node_1405FDA40* pNode = pThis->tMap.Find(pId->nId);
            if (pNode)
                return &pNode->nValue;
        }
    }
    return &pThis->nDefault;
}
