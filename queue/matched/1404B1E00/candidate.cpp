#include <cstdint>

struct D2UnitStrc
{
    unsigned int dwUnitType;        // 0x000
    unsigned int dwClassId;         // 0x004
    unsigned char reserved[284];    // 0x008
    unsigned int dwFlagEx;          // 0x124
};

struct Info_1404B1E00
{
    char pad00[0xA0];           // 0x00
    short nClass;               // 0xA0
};

struct Search_1404B1E00
{
    D2UnitStrc* pFound;     // 0x00
    Info_1404B1E00* pInfo;      // 0x08
};

uint32_t sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380

// Records the first matching player unit that passes the class check.
// 0x00000001404B1E00
void sub_00000001404B1E00(void* pUnused1, void* pUnused2, D2UnitStrc* pUnit, Search_1404B1E00* pSearch)
{
    if (pUnit->dwUnitType == 1 && (pUnit->dwFlagEx & 4) && pSearch->pFound == nullptr
        && sub_000000014029D380(pUnit, pSearch->pInfo->nClass) == 0)
    {
        pSearch->pFound = pUnit;
    }
}
