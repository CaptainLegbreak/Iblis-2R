enum class Entity : unsigned int {};

// Opaque here: their layouts are in the units that define them.
struct Component_1401AF600;
struct Component_1405599C0;
struct Registry_1401B19B0;
struct Registry_14058EF00;
struct Registry_140536880;

Component_1401AF600* sub_00000001401AF600(Registry_1401B19B0* pRegistry, Entity nEntity);   // 0x00000001401AF600
Component_1405599C0* sub_00000001405599C0(Registry_14058EF00* pRegistry, Entity nEntity);   // 0x00000001405599C0
bool sub_0000000140593A30(Registry_140536880* pRegistry, unsigned int nHandle);   // 0x0000000140593A30

struct Target_140563A90;
void sub_0000000140E0A200(Target_140563A90* pTarget, float fValue);   // 0x0000000140E0A200

// What this reads of the 0x250-byte component.
struct Visual_140563A90
{
    char pad00[0x10];
    Target_140563A90* pTarget;      // 0x10
};

// What this reads of the 0x28-byte component: the entity's children.
struct Children_140563A90
{
    unsigned int* pData;            // 0x00
    unsigned long long nCount;      // 0x08
};

struct Unit_140563A90
{
    char pad00[0xA8];
    unsigned int nEntity;           // 0xA8
};

// Passes the value to the entity's visual target and to those of its live children.
// 0x0000000140563A90
void sub_0000000140563A90(void* pUnused, Unit_140563A90** ppUnit, void* pRegistry, float fValue)
{
    unsigned int nEntity = (*ppUnit)->nEntity;
    Visual_140563A90* pVisual = reinterpret_cast<Visual_140563A90*>(sub_00000001401AF600(static_cast<Registry_1401B19B0*>(pRegistry), static_cast<Entity>(nEntity)));
    if (!pVisual)
        return;
    if (pVisual->pTarget)
        sub_0000000140E0A200(pVisual->pTarget, fValue);
    Children_140563A90* pChildren = reinterpret_cast<Children_140563A90*>(sub_00000001405599C0(static_cast<Registry_14058EF00*>(pRegistry), static_cast<Entity>(nEntity)));
    if (!pChildren)
        return;
    unsigned int* pEnd = pChildren->pData + pChildren->nCount;
    for (unsigned int* pChild = pChildren->pData; pChild != pEnd; ++pChild)
    {
        unsigned int nChild = *pChild;
        if (sub_0000000140593A30(static_cast<Registry_140536880*>(pRegistry), nChild))
        {
            Visual_140563A90* pChildVisual = reinterpret_cast<Visual_140563A90*>(sub_00000001401AF600(static_cast<Registry_1401B19B0*>(pRegistry), static_cast<Entity>(nChild)));
            if (pChildVisual && pChildVisual->pTarget)
                sub_0000000140E0A200(pChildVisual->pTarget, fValue);
        }
    }
}
