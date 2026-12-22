// 0x00000001400BDB40  create an item unit from an item packet (parsing its header when no parsed info is given),
// then fill it from the packet; on a parse error, remove it again
struct D2UnitStrc;
struct ItemPacket_1400BDB40
{
    unsigned char nId;                  // 0x00
    unsigned char nAction;              // 0x01
    unsigned char nSize;                // 0x02
    unsigned char nPad;                 // 0x03
    unsigned int dwUnitId;              // 0x04
    unsigned char aData[1];             // 0x08
};
struct ItemInfo_1400BDB40
{
    int nClassId;                       // 0x00
    int n04;                            // 0x04
    unsigned char nQuality;             // 0x08
    char aExtra[11];                    // 0x09
};
struct Unused_1400BDB40 { char c; };

void sub_0000000140279650(unsigned char nVersion, const unsigned char* pData, unsigned long long nSize, int nFlags, ItemInfo_1400BDB40* pInfo, int nMax);   // 0x0000000140279650
void* sub_000000014027DC70(int, int);                                                // 0x000000014027DC70
D2UnitStrc* sub_000000014006F640(void*, int, int, int, int, int, int, bool);          // 0x000000014006F640
void sub_0000000140279890(D2UnitStrc* pItem, const unsigned char* pData, unsigned long long nSize, int nFlags, Unused_1400BDB40 tUnused, int nMax, int* pError);   // 0x0000000140279890
void sub_000000014006EE70(unsigned int dwUnitId, unsigned char nUnitType);           // 0x000000014006EE70

// 0x00000001400BDB40
D2UnitStrc* sub_00000001400BDB40(unsigned char nVersion, ItemPacket_1400BDB40* pPacket, ItemInfo_1400BDB40* pInfo, unsigned short nX, unsigned short nY)
{
    ItemInfo_1400BDB40 tInfo;
    unsigned long long nSize = pPacket->nSize;
    if (!pInfo)
    {
        sub_0000000140279650(nVersion, pPacket->aData, nSize - 8, 0, &tInfo, 0x69);
        pInfo = &tInfo;
    }
    unsigned char nQuality = pInfo->nQuality;
    int nClassId = pInfo->nClassId;
    unsigned int dwUnitId = pPacket->dwUnitId;
    void* pAct = sub_000000014027DC70(nVersion, 4);
    D2UnitStrc* pItem = pAct ? sub_000000014006F640(pAct, dwUnitId, nClassId, nX, nY, 4, nQuality, false) : 0;
    int nError;
    Unused_1400BDB40 tUnused;
    sub_0000000140279890(pItem, pPacket->aData, nSize - 8, 0, tUnused, 0x69, &nError);
    if (nError)
    {
        sub_000000014006EE70(pPacket->dwUnitId, 4);
        return 0;
    }
    return pItem;
}
