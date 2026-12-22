#include <stdint.h>

struct Record_14025BCE0
{
    char aPad000[0x80];
    uint32_t nCode;                         // 0x80
};
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

struct Stats_1401A3BA0
{
    char aPad00[0x18];
    uint32_t nFlags;                        // 0x18
};

struct Unit_1401A3BA0
{
    int nType;                              // 0x00
    uint32_t nClassId;                      // 0x04
    char aPad08[0x10 - 0x08];
    Stats_1401A3BA0* pStats;                // 0x10
    char aPad18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

int sub_0000000140274A20(Unit_1401A3BA0* pUnit);   // 0x0000000140274A20
int sub_0000000140274D40(Unit_1401A3BA0* pUnit);   // 0x0000000140274D40
int sub_0000000140274C10(Unit_1401A3BA0* pUnit);   // 0x0000000140274C10

extern int g_0000000141EDB0C8;              // 0x0000000141EDB0C8
extern unsigned short g_0000000141EDAF64;   // 0x0000000141EDAF64

// True for a type-4 unit with stats flag 0x10 when, in mode 1, the current area's check passes, or, in mode 0, its record's code is "hst ".
// 0x00000001401A3BA0
bool sub_00000001401A3BA0(Unit_1401A3BA0* pUnit)
{
    bool bResult = false;
    if (pUnit)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pUnit->nVersion, pUnit->nClassId);
        if (pRecord && pUnit->nType == 4 && pUnit->pStats)
        {
            uint32_t nFlag = pUnit->pStats->nFlags & 0x10;
            if (nFlag)
            {
                if (g_0000000141EDB0C8 == 1)
                {
                    if ((g_0000000141EDAF64 == 0x9A && sub_0000000140274A20(pUnit))
                        || (g_0000000141EDAF64 == 0x1FF && sub_0000000140274D40(pUnit))
                        || (g_0000000141EDAF64 == 0x200 && sub_0000000140274C10(pUnit)))
                        bResult = true;
                }
                else if (g_0000000141EDB0C8 == 0 && pRecord->nCode == 0x20747368)
                {
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
