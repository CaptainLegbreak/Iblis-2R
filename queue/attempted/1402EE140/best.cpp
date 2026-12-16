#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x12A8];
    void* pLookup12A8;                      // 0x12A8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

int sub_00000001415762C0(const char* szText);   // 0x00000001415762C0
int sub_00000001407D3200(void* pLookup, const char* szText);   // 0x00000001407D3200

// 0x00000001402EE140
void sub_00000001402EE140(uint8_t nVersion, const char* szText, int* pValue)
{
    if (!pValue)
        return;

    if (!szText || !szText[0])
        return;

    if (szText[0] == '-' || (unsigned char)(szText[0] - '0') <= 9)
    {
        *pValue = sub_00000001415762C0(szText);
        return;
    }

    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    void* pLookup = g_0000000141E14C40[nVersion].pDataTables->pLookup12A8;
    if (pLookup)
    {
        int nIndex = sub_00000001407D3200(pLookup, szText);
        if (nIndex >= 0)
        {
            *pValue = nIndex;
            return;
        }
    }
    *pValue = 0;
}
