struct D2UnitStrc;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
};
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
#pragma pack(push, 1)
struct Packet_1400E0560
{
    unsigned char nId;                      // 0x00
    union
    {
        struct
        {
            unsigned char nValue;           // 0x01
            unsigned short nStat;           // 0x02
            int nUnitId;                    // 0x04
        } tByte;
        struct
        {
            unsigned short nStat;           // 0x01
            int nUnitId;                    // 0x03
            unsigned short nValue;          // 0x07
        } tWord;
        struct
        {
            unsigned short nStat;           // 0x01
            int nUnitId;                    // 0x03
            int nValue;                     // 0x07
        } tDword;
    };
};
#pragma pack(pop)
void ITEM_RefreshEquippedItems(D2UnitStrc* pUnit);   // 0x00000001400A7280
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0

inline void Set_1400E0560(int bAdd, int nUnitId, int nStat, int nValue)
{
    Unit* pUnit = CLIENT_FindUnit(nUnitId, 1);
    if (!pUnit)
        return;
    if (nStat == 12)
    {
        Unit* pFound = CLIENT_FindUnit(pUnit->id, static_cast<unsigned char>(pUnit->dwUnitType));
        if (pFound)
            ITEM_RefreshEquippedItems(reinterpret_cast<D2UnitStrc*>(pFound));
    }
    if (bAdd)
        sub_000000014020E6B0(reinterpret_cast<D2UnitStrc*>(pUnit), nStat, nValue);
    else
        STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
}

// Sets or adds to a monster's stat, sent as a byte, a word or a whole number; a new level puts its items on again.
// 0x00000001400E0560
void sub_00000001400E0560(const Packet_1400E0560* pPacket)
{
    int bAdd = 0;
    int nValue;
    int nUnitId;
    int nStat;
    switch (pPacket->nId)
    {
    case 0x9E:
        nStat = pPacket->tByte.nStat;
        nValue = pPacket->tByte.nValue;
        nUnitId = pPacket->tByte.nUnitId;
        break;
    case 0x9F:
        nValue = pPacket->tWord.nValue;
        nUnitId = pPacket->tWord.nUnitId;
        nStat = pPacket->tWord.nStat;
        break;
    case 0xA0:
        nValue = pPacket->tDword.nValue;
        nUnitId = pPacket->tDword.nUnitId;
        nStat = pPacket->tDword.nStat;
        break;
    case 0xA1:
        bAdd = 1;
        nStat = pPacket->tByte.nStat;
        nValue = pPacket->tByte.nValue;
        nUnitId = pPacket->tByte.nUnitId;
        break;
    case 0xA2:
        nValue = pPacket->tWord.nValue;
        bAdd = 1;
        nUnitId = pPacket->tWord.nUnitId;
        nStat = pPacket->tWord.nStat;
        break;
    default:
        return;
    }
    Unit* pUnit = CLIENT_FindUnit(nUnitId, 1); const int nStatId = nStat;
    if (!pUnit)
        return;
    if (nStatId == 12)
    {
        Unit* pFound = CLIENT_FindUnit(pUnit->id, static_cast<unsigned char>(pUnit->dwUnitType));
        if (pFound)
            ITEM_RefreshEquippedItems(reinterpret_cast<D2UnitStrc*>(pFound));
    }
    if (bAdd)
        sub_000000014020E6B0(reinterpret_cast<D2UnitStrc*>(pUnit), nStatId, nValue);
    else
        STATLIST_SetUnitStat(pUnit, nStatId, nValue, 0);
}
