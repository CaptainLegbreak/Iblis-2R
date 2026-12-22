struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30
void SetStat(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410
void sub_00000001400FC660(Unit* pUnit, int nX, int nValue);   // 0x00000001400FC660
#pragma pack(push, 1)
struct Packet1400FCDD0
{
    unsigned char nHeader;
    unsigned short nX;
    unsigned short nY;
    int nUnitId;
    int nValue;
};
#pragma pack(pop)

// Applies the packet to the unit it names, if that unit exists.
// 0x00000001400FCDD0
void sub_00000001400FCDD0(Packet1400FCDD0* pPacket)
{
    int nValue = pPacket->nValue;
    Unit* pUnit = sub_000000014006DD30(pPacket->nUnitId, 0);
    if (pUnit)
    {
        int nX = pPacket->nX;
        SetStat(pUnit, nX, nValue, pPacket->nY);
        sub_00000001400FC660(pUnit, nX, nValue);
    }
}
