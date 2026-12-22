struct D2GlobalStateStrc;
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30

struct Pool_140548960;
struct Registry_140548960
{
    Pool_140548960& Assure();   // 0x0000000140548960
};

struct Owner_140953080;
bool sub_0000000140953080(Owner_140953080* pOwner);   // 0x0000000140953080
struct Owner_140953100;
void sub_0000000140953100(Owner_140953100* pOwner);   // 0x0000000140953100

// The component: its owner pointer first.
struct Component_14083E120
{
    void* pOwner;                           // 0x00
    char unk0x08[0x30 - 0x08];
};

// The component's storage as this function reads it: the sparse pages and the dense values.
struct Pool_14083E120
{
    char unk0x00[0x08];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char unk0x18[0x38 - 0x18];
    Component_14083E120* pValues;           // 0x38

    __forceinline bool Contains(unsigned int nEntity)
    {
        unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage]
            && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    __forceinline unsigned long long Index(unsigned int nEntity)
    {
        return ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    __forceinline Component_14083E120* TryGet(unsigned int nEntity)
    {
        return Contains(nEntity) ? &pValues[Index(nEntity)] : nullptr;
    }
};

struct EntityList_14083E120
{
    unsigned int* pEntities;                // 0x00
    unsigned long long nCount;              // 0x08
};

// For each listed entity that has the component with an owner, runs the owner's action when its check passes.
// 0x000000014083E120
void sub_000000014083E120(void* pUnused1, void* pUnused2, EntityList_14083E120* pList, Registry_140548960** ppRegistry)
{
    Registry_140548960* pRegistry = *ppRegistry;
    sub_000000014085BA30();
    unsigned int* pEnd = pList->pEntities + pList->nCount;
    for (unsigned int* pEntity = pList->pEntities; pEntity != pEnd; ++pEntity)
    {
        unsigned int nEntity = *pEntity;
        Pool_14083E120* pPool = (Pool_14083E120*)&pRegistry->Assure();
        Component_14083E120* pComponent = pPool->TryGet(nEntity);
        if (pComponent && pComponent->pOwner && sub_0000000140953080((Owner_140953080*)pComponent->pOwner))
            sub_0000000140953100((Owner_140953100*)pComponent->pOwner);
    }
}
