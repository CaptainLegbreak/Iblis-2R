struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    unsigned char aUnk08[0x11C];
    unsigned int dwFlagEx;           // 0x124
};

// Which item to make, and where.
struct ItemPlace_1402E24B0
{
    int nClassId;                    // 0x00
    unsigned short nX;               // 0x04
    unsigned short nY;               // 0x06
    unsigned char nMode;             // 0x08
    int nUnk0C;                      // 0x0C
    int nUnk10;                      // 0x10
    int nSocketed;                   // 0x14
};

// The packet that describes an item: its size, the unit's id and the packed item.
struct ItemPacket_1400A6CF0
{
    unsigned char nPacketId;         // 0x00
    unsigned char nAction;           // 0x01
    unsigned char nPacketSize;       // 0x02
    unsigned char nUnk03;            // 0x03
    int nUnitId;                     // 0x04
    unsigned char aUnk08[5];
    unsigned char aData[1];          // 0x0D
};

extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
extern int g_00000001418E5188;   // 0x00000001418E5188
int sub_00000001402328B0(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_1402E24B0* pPlace, int nVersion);   // 0x00000001402328B0
unsigned long long sub_0000000140232AF0(D2UnitStrc* pItem, const void* pData, unsigned long long nSize, int bSave, void* pUnused,
                                        int nVersion, int* pError);   // 0x0000000140232AF0
D2UnitStrc* sub_0000000140236D60(unsigned char nVersion, int nType);   // 0x0000000140236D60
// iblis: differs the original extends the byte only at each call, and the result goes on as a unit
D2UnitStrc* sub_0000000140067E60(void* pUnit, int nId, int nClassId, int nX, int nY, int nType, int nMode, bool bFlag);   // 0x0000000140067E60
struct Unit_140067700
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int nUnitId;                            // 0x08
    char aUnk0C[0x158 - 0x0C];
    Unit_140067700* pListNext;              // 0x158
};
void sub_0000000140069B10(Unit_140067700* pUnit);   // 0x0000000140069B10
void sub_0000000140067700(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
struct UnitHashTable_140067470
{
    Unit_140067700* apFirst[128];           // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
inline void RemoveServerSideUnit(int nUnitId, int nUnitType)
{
    Unit_140067700** pBucket = &g_0000000141DD0B10[nUnitType].apFirst[nUnitId & 0x7F];
    Unit_140067700* pPrevious = nullptr;
    for (Unit_140067700* pUnit = *pBucket; pUnit; pPrevious = pUnit, pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId && pUnit->nUnitType == nUnitType)
        {
            if (!pPrevious) *pBucket = pUnit->pListNext; else pPrevious->pListNext = pUnit->pListNext; 
            sub_0000000140069B10(pUnit);
            return;
        }
    }
}

inline void NextLocalUnitId()
{
    if (++g_00000001418E5188 == -1)
        g_00000001418E5188 = 0;
}

inline D2UnitStrc* CreateItem(unsigned char nVersion, int nId, int nClassId, unsigned char nMode)
{
    void* pUnit = sub_0000000140236D60(nVersion, 4);
    if (!pUnit)
        return nullptr;
    return sub_0000000140067E60(pUnit, nId, nClassId, 0, 0, 4, nMode, false);
}

inline D2UnitStrc* CreateLocalItem(int nClassId, int nMode)
{
    NextLocalUnitId();
    D2UnitStrc* pUnit = sub_0000000140236D60(g_0000000141C78ABF, 4);
    if (!pUnit)
        return nullptr;
    pUnit->dwFlagEx |= 0x600000;
    return sub_0000000140067E60(pUnit, g_00000001418E5188, nClassId, 0, 0, 4, nMode, false);
}

// Makes the client's item that a packet describes; a local one gets an id of the client's own.
// 0x00000001400A6CF0
D2UnitStrc* sub_00000001400A6CF0(unsigned char nVersion, const ItemPacket_1400A6CF0* pPacket, const ItemPlace_1402E24B0* pPlace,
                                 void* pUnused4, void* pUnused5, int nUnused6, int bLocal)
{
    const unsigned long long nSize = pPacket->nPacketSize;
    ItemPlace_1402E24B0 tPlace;
    if (!pPlace)
    {
        sub_00000001402328B0(nVersion, pPacket->aData, nSize - 13, 0, &tPlace, 0x69);
        pPlace = &tPlace;
    }
    int nError;
    D2UnitStrc* pItem;
    if (bLocal)
        pItem = CreateLocalItem(pPlace->nClassId, pPlace->nMode);
    else
        pItem = CreateItem(nVersion, pPacket->nUnitId, pPlace->nClassId, pPlace->nMode);
    sub_0000000140232AF0(pItem, pPacket->aData, nSize - 13, 0, nullptr, 0x69, &nError);
    if (nError)
    {
        if (bLocal)
            RemoveServerSideUnit(pPacket->nUnitId, 4);
        else
            sub_0000000140067700(g_0000000141DCF310[4].apFirst, pPacket->nUnitId & 0x7F, pPacket->nUnitId, 4);
        return nullptr;
    }
    return pItem;
}
