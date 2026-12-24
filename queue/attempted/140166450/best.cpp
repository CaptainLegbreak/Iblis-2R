#include <stdint.h>

struct Record_140214DE0
{
    char aPad000[0x80];
    uint32_t nCode;                         // 0x80
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

struct Stats_140166450
{
    char aPad00[0x18];
    uint32_t nFlags;                        // 0x18
};

struct Unit_140166450
{
    int nType;                              // 0x00
    uint32_t nClassId;                      // 0x04
    char aPad08[0x10 - 0x08];
    Stats_140166450* pStats;                // 0x10
    char aPad18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

int sub_000000014022DDC0(Unit_140166450* pUnit);   // 0x000000014022DDC0
int sub_000000014022E140(Unit_140166450* pUnit);   // 0x000000014022E140
int sub_000000014022DFF0(Unit_140166450* pUnit);   // 0x000000014022DFF0

extern int g_0000000141DEBE60;              // 0x0000000141DEBE60
extern unsigned short g_0000000141DEBCF4;   // 0x0000000141DEBCF4

// True for a type-4 unit with stats flag 0x10 when, in mode 1, the current area's check passes, or, in mode 0, its record's code is "hst ".
__forceinline unsigned int ITEMS_CheckItemFlag(Unit_140166450* pItem, unsigned int dwFlag)
{
    if (pItem->nType == 4 && pItem->pStats)
        return pItem->pStats->nFlags & dwFlag;
    return 0;
}

// 0x0000000140166450
bool sub_0000000140166450(Unit_140166450* pUnit, void* pUnused)
{
    bool bResult = false;
    if (pUnit)
    {
        struct W_pRecord_1 { Record_140214DE0* v; }; W_pRecord_1 w_pRecord; w_pRecord.v = sub_0000000140214DE0(pUnit->nVersion, pUnit->nClassId);
        if (w_pRecord.v && ITEMS_CheckItemFlag(pUnit, 0x10))
        {
            if (g_0000000141DEBE60 == 1)
            {
                if ((g_0000000141DEBCF4 == 0x9A && sub_000000014022DDC0(pUnit))
                    || (g_0000000141DEBCF4 == 0x1FF && sub_000000014022E140(pUnit))
                    || (g_0000000141DEBCF4 == 0x200 && sub_000000014022DFF0(pUnit)))
                    bResult = true;
            }
            else if (g_0000000141DEBE60 == 0 && w_pRecord.v->nCode == 0x20747368)
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
