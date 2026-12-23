enum class Entity : unsigned int {};
struct Component_14055C660;
struct Registry_14053B080;
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity);   // 0x000000014055C660
void* sub_00000001406DB100();   // 0x00000001406DB100
struct Filter_14091A030;
void sub_000000014091A030(Filter_14091A030* pFilter);   // 0x000000014091A030

struct EntityList_1405F5EA0
{
    char aPad00[0x10];
    Entity* pData;              // 0x10
    unsigned long long nCount;  // 0x18
};

struct Slot_1405F5EA0
{
    EntityList_1405F5EA0* pEntities;    // 0x000
    char aPad008[0x1D4 - 0x8];
    bool bLocked;                       // 0x1D4
    char aPad1D5[0x1E8 - 0x1D5];
};

struct Slots_1405F5EA0
{
    char aPad0000[0x7ED8];
    Slot_1405F5EA0 aSlots[65];          // 0x7ED8
};
extern char g_0000000141E16BB0[];   // 0x0000000141E16BB0
// iblis: differs the slot table seen as its typed layout; char[] elsewhere only takes its address

inline void SetFlag_1405F5EA0(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_000000014091A030((Filter_14091A030*)pFlags);
    }
}

// For slot nSlot (0 to 64) when it is not locked: on every entity of its list that has the component, clears the
// top flag bit and sets bit 9, notifying each change.
// 0x00000001405F5EA0
void sub_00000001405F5EA0(int nSlot)
{
    if ((unsigned int)nSlot > 0x40)
        return;
    if ((*(Slots_1405F5EA0*)g_0000000141E16BB0).aSlots[nSlot].bLocked)
        return;
    Registry_14053B080* pRegistry = static_cast<Registry_14053B080*>(sub_00000001406DB100());
    EntityList_1405F5EA0* pList = (*(Slots_1405F5EA0*)g_0000000141E16BB0).aSlots[nSlot].pEntities;
    for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
    {
        Component_14055C660* pComponent = sub_000000014055C660(pRegistry, *p);
        if (pComponent)
        {
            unsigned int* pFlags = *reinterpret_cast<unsigned int**>(pComponent);
            SetFlag_1405F5EA0(pFlags, *pFlags & 0x7FFFFFFF);
            pFlags = *reinterpret_cast<unsigned int**>(pComponent);
            SetFlag_1405F5EA0(pFlags, *pFlags | 0x200);
        }
    }
}
