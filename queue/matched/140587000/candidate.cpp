enum class Entity : unsigned int {};
struct Component_1404EDD10;
struct Registry_1404CC7E0;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

struct EntityList_140587000
{
    char aPad00[0x10];
    Entity* pData;              // 0x10
    unsigned long long nCount;  // 0x18
};

struct Slot_140587000
{
    EntityList_140587000* pEntities;    // 0x000
    char aPad008[0x1D4 - 0x8];
    bool bLocked;                       // 0x1D4
    char aPad1D5[0x1E8 - 0x1D5];
};

struct Slots_140587000
{
    char aPad0000[0x7ED8];
    Slot_140587000 aSlots[65];          // 0x7ED8
};
struct Global_140583CC0;
extern Global_140583CC0 g_0000000141D27930;   // 0x0000000141D27930

inline void SetFlag_140587000(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_00000001408A8A20((Filter_1408A8A20*)pFlags);
    }
}

// For slot nSlot (0 to 64) when it is not locked: on every entity of its list that has the component, clears the
// top flag bit and sets bit 9, notifying each change.
// 0x0000000140587000
void sub_0000000140587000(int nSlot)
{
    if ((unsigned int)nSlot > 0x40)
        return;
    if ((*(Slots_140587000*)((char*)&g_0000000141D27930)).aSlots[nSlot].bLocked)
        return;
    Registry_1404CC7E0* pRegistry = static_cast<Registry_1404CC7E0*>(sub_000000014066B4D0());
    EntityList_140587000* pList = (*(Slots_140587000*)((char*)&g_0000000141D27930)).aSlots[nSlot].pEntities;
    for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
    {
        Component_1404EDD10* pComponent = sub_00000001404EDD10(pRegistry, *p);
        if (pComponent)
        {
            unsigned int* pFlags = *reinterpret_cast<unsigned int**>(pComponent);
            SetFlag_140587000(pFlags, *pFlags & 0x7FFFFFFF);
            pFlags = *reinterpret_cast<unsigned int**>(pComponent);
            SetFlag_140587000(pFlags, *pFlags | 0x200);
        }
    }
}
