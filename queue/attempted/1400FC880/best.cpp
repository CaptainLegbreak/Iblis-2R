struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[4];
    int dwUnitId;                           // 0x08
};
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_00000001400BE470(D2UnitStrc* pUnit);   // 0x00000001400BE470
void sub_0000000140254410(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0

#pragma pack(push, 1)
struct StatByte_1400FC880
{
    unsigned char nHeader;                  // 0x00
    unsigned char nValue;                   // 0x01
    unsigned short nStat;                   // 0x02
    int nUnitId;                            // 0x04
};
struct StatWord_1400FC880
{
    unsigned char nHeader;                  // 0x00
    unsigned short nStat;                   // 0x01
    int nUnitId;                            // 0x03
    unsigned short nValue;                  // 0x07
};
struct StatDword_1400FC880
{
    unsigned char nHeader;                  // 0x00
    unsigned short nStat;                   // 0x01
    int nUnitId;                            // 0x03
    int nValue;                             // 0x07
};
#pragma pack(pop)

// Applies a monster stat packet (0x9E to 0xA2): byte, word or dword values, set or added.
// 0x00000001400FC880
void sub_00000001400FC880(const unsigned char* pPacket)
{
    int bAdd = 0;
    unsigned short nStat;
    int nUnitId;
    int nValue;
    switch (pPacket[0]) {
    case 0xA1:
        bAdd = 1;
    case 0x9E:
        nStat = ((const StatByte_1400FC880*)pPacket)->nStat;
        nUnitId = ((const StatByte_1400FC880*)pPacket)->nUnitId;
        nValue = ((const StatByte_1400FC880*)pPacket)->nValue;
        break;
    case 0x9F:
        nValue = ((const StatWord_1400FC880*)pPacket)->nValue;
        nUnitId = ((const StatWord_1400FC880*)pPacket)->nUnitId;
        nStat = ((const StatWord_1400FC880*)pPacket)->nStat;
        break;
    case 0xA0:
        nValue = ((const StatDword_1400FC880*)pPacket)->nValue;
        nUnitId = ((const StatDword_1400FC880*)pPacket)->nUnitId;
        nStat = ((const StatDword_1400FC880*)pPacket)->nStat;
        break;
    case 0xA2:
        nValue = ((const StatWord_1400FC880*)pPacket)->nValue;
        bAdd = 1;
        nStat = ((const StatWord_1400FC880*)pPacket)->nStat;
        nUnitId = ((const StatWord_1400FC880*)pPacket)->nUnitId;
        break;
    default:
        return;
    }
    D2UnitStrc* pUnit = sub_000000014006DD30(nUnitId, 1);
    if (!pUnit)
        return;
    if (nStat == 12) {
        D2UnitStrc* pSelf = sub_000000014006DD30(pUnit->dwUnitId, (unsigned char)pUnit->dwUnitType);
        if (pSelf)
            sub_00000001400BE470(pSelf);
    }
    if (bAdd)
        sub_00000001402544F0(pUnit, nStat, nValue);
    else
        sub_0000000140254410(pUnit, nStat, nValue, 0);
}
