enum class Entity : unsigned int {};

// Opaque here: their layouts are in the units that define them.
struct Component_140171CB0;
struct Component_1404EB120;
struct Registry_140174060;
struct Registry_140520530;
struct Registry_1404C7FE0;

Component_140171CB0* sub_0000000140171CB0(Registry_140174060* pRegistry, Entity nEntity);   // 0x0000000140171CB0
Component_1404EB120* sub_00000001404EB120(Registry_140520530* pRegistry, Entity nEntity);   // 0x00000001404EB120
bool sub_00000001405250A0(Registry_1404C7FE0* pRegistry, unsigned int nHandle);   // 0x00000001405250A0

struct Target_1404F5040;
void sub_0000000140D85F30(Target_1404F5040* pTarget, float fValue);   // 0x0000000140D85F30

// What this reads of the 0x250-byte component.
struct Visual_1404F5040
{
    char pad00[0x10];
    Target_1404F5040* pTarget;      // 0x10
};

// What this reads of the 0x28-byte component: the entity's children.
struct Children_1404F5040
{
    unsigned int* pData;            // 0x00
    unsigned long long nCount;      // 0x08
};

struct Unit_1404F5040
{
    char pad00[0xA8];
    unsigned int nEntity;           // 0xA8
};

// Passes the value to the entity's visual target and to those of its live children.
// 0x00000001404F5040
void sub_00000001404F5040(void* pUnused, Unit_1404F5040** ppUnit, void* pRegistry, float fValue)
{
    unsigned int nEntity = (*ppUnit)->nEntity;
    Visual_1404F5040* pVisual = reinterpret_cast<Visual_1404F5040*>(sub_0000000140171CB0(static_cast<Registry_140174060*>(pRegistry), static_cast<Entity>(nEntity)));
    if (!pVisual)
        return;
    if (pVisual->pTarget)
        sub_0000000140D85F30(pVisual->pTarget, fValue);
    Children_1404F5040* pChildren = reinterpret_cast<Children_1404F5040*>(sub_00000001404EB120(static_cast<Registry_140520530*>(pRegistry), static_cast<Entity>(nEntity)));
    if (!pChildren)
        return;
    unsigned int* pEnd = pChildren->pData + pChildren->nCount;
    for (unsigned int* pChild = pChildren->pData; pChild != pEnd; ++pChild)
    {
        unsigned int nChild = *pChild;
        if (sub_00000001405250A0(static_cast<Registry_1404C7FE0*>(pRegistry), nChild))
        {
            Visual_1404F5040* pChildVisual = reinterpret_cast<Visual_1404F5040*>(sub_0000000140171CB0(static_cast<Registry_140174060*>(pRegistry), static_cast<Entity>(nChild)));
            if (pChildVisual && pChildVisual->pTarget)
                sub_0000000140D85F30(pChildVisual->pTarget, fValue);
        }
    }
}
