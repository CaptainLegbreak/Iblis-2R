// iblis: std:c++17
enum class Entity : unsigned int {};

struct Component_14054CA70
{
    char aData[0xC0];
    Entity nParent;             // 0xC0
    char aDataC4[0xD0 - 0xC4];
};
struct Registry_1401B2D50;
Component_14054CA70* sub_000000014054CA70(Registry_1401B2D50* pRegistry, Entity nEntity);   // 0x000000014054CA70

// The parent's list of children.
struct Component_1405599C0
{
    Entity* pChildren;          // 0x00
    unsigned long long nCount;  // 0x08
    char aData10[0x28 - 0x10];
};
struct Registry_14058EF00;
Component_1405599C0* sub_00000001405599C0(Registry_14058EF00* pRegistry, Entity nEntity);   // 0x00000001405599C0

struct Registry_1409039F0
{
    char ab0000[0x30];
    Entity* pEntitiesBegin;     // 0x30
    Entity* pEntitiesEnd;       // 0x38

    // basic_registry::valid: the slot of the entity's index holds the entity itself.
    bool Valid(Entity nEntity) const
    {
        unsigned long long nIndex = (unsigned int)nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nIndex] == nEntity;
    }
};

// Takes the entity out of its parent's list of children (swapping in the last one).
// 0x00000001409039F0
void sub_00000001409039F0(Registry_1409039F0* pRegistry, Entity nEntity)
{
    if (!pRegistry->Valid(nEntity))
        return;
    Component_14054CA70* pNode = sub_000000014054CA70((Registry_1401B2D50*)pRegistry, nEntity);
    if (!pNode)
        return;
    Entity nParent = pNode->nParent;
    if (!pRegistry->Valid(nParent))
        return;
    Component_1405599C0* pList = sub_00000001405599C0((Registry_14058EF00*)pRegistry, nParent);
    if (!pList)
        return;
    Entity* pEnd = pList->pChildren + pList->nCount;
    Entity* p = pList->pChildren;
    for (; p != pEnd; ++p)
        if (*p == nEntity)
            break;
    if (p == pEnd)
        return;
    // Unordered erase: the last child takes the removed one's place.
    Entity* pLast = pList->pChildren + pList->nCount - 1;
    if (p != pLast)
        *p = *pLast;
    --pList->nCount;
}
