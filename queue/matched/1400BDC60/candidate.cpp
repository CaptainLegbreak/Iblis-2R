struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    unsigned char aUnk08[0x11C];
    unsigned int dwFlagEx;           // 0x124
};

// Which item to make, and where.
struct ItemPlace_14032B810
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
struct ItemPacket_1400BDC60
{
    unsigned char nPacketId;         // 0x00
    unsigned char nAction;           // 0x01
    unsigned char nPacketSize;       // 0x02
    unsigned char nUnk03;            // 0x03
    int nUnitId;                     // 0x04
    unsigned char aUnk08[5];
    unsigned char aData[1];          // 0x0D
};

extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
extern int g_00000001419D4168;   // 0x00000001419D4168
int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_14032B810* pPlace, int nVersion);   // 0x0000000140279650
unsigned long long sub_0000000140279890(D2UnitStrc* pItem, const void* pData, unsigned long long nSize, int bSave, void* pUnused,
                                        int nVersion, int* pError);   // 0x0000000140279890
D2UnitStrc* sub_000000014027DC70(unsigned char nVersion, int nType);   // 0x000000014027DC70
// iblis: differs the original extends the byte only at each call, and the result goes on as a unit
D2UnitStrc* sub_000000014006F640(void* pUnit, int nId, int nClassId, int nX, int nY, int nType, int nMode, bool bFlag);   // 0x000000014006F640
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs one full-width 4 is set for both calls before the branch
void sub_000000014006EEE0(int nUnitId, int nUnitType);   // 0x000000014006EEE0

inline void NextLocalUnitId()
{
    if (++g_00000001419D4168 == -1)
        g_00000001419D4168 = 0;
}

inline D2UnitStrc* CreateItem(unsigned char nVersion, int nId, int nClassId, unsigned char nMode)
{
    void* pUnit = sub_000000014027DC70(nVersion, 4);
    if (!pUnit)
        return nullptr;
    return sub_000000014006F640(pUnit, nId, nClassId, 0, 0, 4, nMode, false);
}

inline D2UnitStrc* CreateLocalItem(int nClassId, int nMode)
{
    NextLocalUnitId();
    D2UnitStrc* pUnit = sub_000000014027DC70(g_0000000141D67CD0, 4);
    if (!pUnit)
        return nullptr;
    pUnit->dwFlagEx |= 0x600000;
    return sub_000000014006F640(pUnit, g_00000001419D4168, nClassId, 0, 0, 4, nMode, false);
}

// Makes the client's item that a packet describes; a local one gets an id of the client's own.
// 0x00000001400BDC60
D2UnitStrc* sub_00000001400BDC60(unsigned char nVersion, const ItemPacket_1400BDC60* pPacket, const ItemPlace_14032B810* pPlace,
                                 void* pUnused4, void* pUnused5, int nUnused6, int bLocal)
{
    const unsigned long long nSize = pPacket->nPacketSize;
    ItemPlace_14032B810 tPlace;
    if (!pPlace)
    {
        sub_0000000140279650(nVersion, pPacket->aData, nSize - 13, 0, &tPlace, 0x69);
        pPlace = &tPlace;
    }
    int nError;
    D2UnitStrc* pItem;
    if (bLocal)
        pItem = CreateLocalItem(pPlace->nClassId, pPlace->nMode);
    else
        pItem = CreateItem(nVersion, pPacket->nUnitId, pPlace->nClassId, pPlace->nMode);
    sub_0000000140279890(pItem, pPacket->aData, nSize - 13, 0, nullptr, 0x69, &nError);
    if (nError)
    {
        if (bLocal)
            sub_000000014006EEE0(pPacket->nUnitId, 4);
        else
            sub_000000014006EE70(pPacket->nUnitId, 4);
        return nullptr;
    }
    return pItem;
}
