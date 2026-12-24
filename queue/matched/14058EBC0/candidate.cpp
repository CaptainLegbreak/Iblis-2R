enum class Entity : unsigned int {};
struct Id_14058EBC0
{
    int nType;                                  // 0x00
    int nId;                                    // 0x04
};
struct Component_1404DD630
{
    void* p00;                                  // 0x00
    Id_14058EBC0* pId;                          // 0x08
};
struct Registry_140511600;
Component_1404DD630* sub_00000001404DD630(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD630
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Node_14058EBC0
{
    Node_14058EBC0* pNext;                      // 0x00
    int nKey;                                   // 0x08
    int nValue;                                 // 0x0C
};

struct Map_14058EBC0
{
    unsigned long long nBuckets;                // 0x00
    Node_14058EBC0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14058EBC0* Find(long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14058EBC0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14058EBC0* pNode = *ppSlot; pNode && (int)nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Object_14058EBC0
{
    int nDefault;                               // 0x00
    int n04;                                    // 0x04
    Map_14058EBC0 tMap;                         // 0x08
};

struct Unit_14058EBC0
{
    char pad00[0xA8];
    Entity nEntity;                             // 0xA8
};

// The value kept for the unit's own id when it is of type 0, otherwise the default.
// 0x000000014058EBC0
int* sub_000000014058EBC0(Object_14058EBC0* pThis, Unit_14058EBC0** ppUnit)
{
    Registry_140511600* pRegistry = (Registry_140511600*)sub_000000014066B4D0();
    Component_1404DD630* pComponent = sub_00000001404DD630(pRegistry, (*ppUnit)->nEntity);
    if (pComponent)
    {
        Id_14058EBC0* pId = pComponent->pId;
        if (pId && pId->nType == 0)
        {
            Node_14058EBC0* pNode = pThis->tMap.Find(pId->nId);
            if (pNode)
                return &pNode->nValue;
        }
    }
    return &pThis->nDefault;
}
