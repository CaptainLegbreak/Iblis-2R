#include <cstdint>

struct D2UnitStrc
{
    unsigned int dwUnitType;        // 0x000
    unsigned int dwClassId;         // 0x004
    unsigned char reserved[284];    // 0x008
    unsigned int dwFlagEx;          // 0x124
};

struct Info_140466350
{
    char pad00[0xA0];           // 0x00
    short nClass;               // 0xA0
};

struct Search_140466350
{
    D2UnitStrc* pFound;     // 0x00
    Info_140466350* pInfo;      // 0x08
};

uint32_t sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660

// Records the first matching player unit that passes the class check.
// 0x0000000140466350
void sub_0000000140466350(void* pUnused1, void* pUnused2, D2UnitStrc* pUnit, Search_140466350* pSearch)
{
    if (pUnit->dwUnitType == 1 && (pUnit->dwFlagEx & 4) && pSearch->pFound == nullptr
        && sub_0000000140255660(pUnit, pSearch->pInfo->nClass) == 0)
    {
        pSearch->pFound = pUnit;
    }
}
