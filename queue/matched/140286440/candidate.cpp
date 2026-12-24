#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;

struct D2DataTablesStrc
{
    char unk0x00[0x248];
    int nPropertiesTxtRecordCount;          // 0x280: compared as a 32-bit int here
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2UnitStrc;
struct D2PropertyCodeStrc{short nIndex;unsigned short nType;};
struct D2PropertyStrc
{
    union
    {
        struct { short nProperty; short nPropertyHigh; };
        int nPropertyCode;
        D2PropertyCodeStrc code;
    };
    int nLayer;
    int nMin;
    int nMax;
};

typedef void (*Handler_140286440)(uint8_t nVersion, int nMode, D2UnitStrc* pArg3, D2UnitStrc* pUnit, D2PropertyStrc* pEvent, int nParam, int nZero, int nArg10, int nArg11, void* pArg12);

struct HandlerRow_140286440
{
    Handler_140286440 pfHandler;            // 0x00
    int nParam;                             // 0x08
};

extern HandlerRow_140286440 g_00000001418FFFC0[];   // 0x00000001418FFFC0

unsigned short sub_000000014022EFB0(Unit*); // 0x000000014022EFB0
void sub_000000014028A490(int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods, int nArg5, int nArg6, const D2PropertyStrc* pProperty, int nArg8, int nArg9, void* pArg10);   // 0x000000014028A490

// 0x0000000140286440
void sub_0000000140286440(uint8_t nVersion, int nMode, D2UnitStrc* pArg3, D2UnitStrc* pUnit, void* pArg5, int nArg6, int nArg7, void* pArg8, D2PropertyStrc* pEvent, int nArg10, int nArg11, void* pArg12)
{
    if (sub_000000014022EFB0((Unit*)pUnit) >= 1)
    {
        sub_000000014028A490(nMode, pArg3, pUnit, pArg5, nArg6, nArg7, pEvent, nArg10, nArg11, pArg12);
        return;
    }
    D2_ASSERT(pEvent);
    if (pEvent->nPropertyHigh == 0)
    {
        int nId = pEvent->nProperty;
        if (nId >= 0)
        {
            D2_ASSERT(nVersion >= 1 && nVersion <= 3);
            if (nId < g_aDataTables[nVersion].pDataTables->nPropertiesTxtRecordCount)
            {
                Handler_140286440 pfHandler = g_00000001418FFFC0[nId].pfHandler;
                if (pfHandler)
                {
                    pfHandler(nVersion, nMode, pArg3, pUnit, pEvent, g_00000001418FFFC0[nId].nParam, 0, nArg10, nArg11, pArg12);
                }
            }
        }
    }
}
