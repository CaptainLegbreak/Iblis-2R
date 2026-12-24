// 0x00000001400A6BC0  create an item unit from an item packet (parsing its header when no parsed info is given),
// then fill it from the packet; on a parse error, remove it again
struct D2UnitStrc;
struct ItemPacket_1400A6BC0
{
    unsigned char nId;                  // 0x00
    unsigned char nAction;              // 0x01
    unsigned char nSize;                // 0x02
    unsigned char nPad;                 // 0x03
    unsigned int dwUnitId;              // 0x04
    unsigned char aData[1];             // 0x08
};
struct ItemInfo_1400A6BC0
{
    int nClassId;                       // 0x00
    int n04;                            // 0x04
    unsigned char nQuality;             // 0x08
    char aExtra[11];                    // 0x09
};
struct Unused_1400A6BC0 { char c; };

void sub_00000001402328B0(unsigned char nVersion, const unsigned char* pData, unsigned long long nSize, int nFlags, ItemInfo_1400A6BC0* pInfo, int nMax);   // 0x00000001402328B0
void* sub_0000000140236D60(int, int);                                                // 0x0000000140236D60
D2UnitStrc* sub_0000000140067E60(void*, int, int, int, int, int, int, bool);          // 0x0000000140067E60
void sub_0000000140232AF0(D2UnitStrc* pItem, const unsigned char* pData, unsigned long long nSize, int nFlags, Unused_1400A6BC0 tUnused, int nMax, int* pError);   // 0x0000000140232AF0
void sub_0000000140067700(unsigned int dwUnitId, unsigned char nUnitType);           // 0x0000000140067700

// 0x00000001400A6BC0
D2UnitStrc* sub_00000001400A6BC0(unsigned char nVersion, ItemPacket_1400A6BC0* pPacket, ItemInfo_1400A6BC0* pInfo, unsigned short nX, unsigned short nY)
{
    ItemInfo_1400A6BC0 tInfo;
    unsigned long long nSize = pPacket->nSize;
    if (!pInfo)
    {
        sub_00000001402328B0(nVersion, pPacket->aData, nSize - 8, 0, &tInfo, 0x69);
        pInfo = &tInfo;
    }
    unsigned char nQuality = pInfo->nQuality;
    int nClassId = pInfo->nClassId;
    unsigned int dwUnitId = pPacket->dwUnitId;
    void* pAct = sub_0000000140236D60(nVersion, 4);
    D2UnitStrc* pItem = pAct ? sub_0000000140067E60(pAct, dwUnitId, nClassId, nX, nY, 4, nQuality, false) : 0;
    int nError;
    Unused_1400A6BC0 tUnused;
    sub_0000000140232AF0(pItem, pPacket->aData, nSize - 8, 0, tUnused, 0x69, &nError);
    if (nError)
    {
        sub_0000000140067700(pPacket->dwUnitId, 4);
        return 0;
    }
    return pItem;
}
