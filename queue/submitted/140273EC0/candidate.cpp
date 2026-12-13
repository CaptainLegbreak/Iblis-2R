#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char unk0x00[0xC8];
    int nType;                              // 0xC8
    char unk0xCC[0x1C0 - 0xCC];
};

struct TypeEntry_140273EC0
{
    int nType;                              // 0x00
    unsigned short nValue;                  // 0x04
};

extern TypeEntry_140273EC0 g_0000000141D29440[8];   // 0x0000000141D29440
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// Looks up the record's type in the 8-entry table and returns its value, or 0 when the type is not listed.
// 0x0000000140273EC0
unsigned short sub_0000000140273EC0(uint8_t nVersion, uint32_t nIndex)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nIndex);
    D2_ASSERT(pRecord);

    for (unsigned int i = 0; i < 8; ++i)
    {
        if (pRecord->nType == g_0000000141D29440[i].nType)
            return g_0000000141D29440[i].nValue;
    }
    return 0;
}
