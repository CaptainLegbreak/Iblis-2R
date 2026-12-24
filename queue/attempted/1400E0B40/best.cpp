struct Unit;
Unit* sub_0000000140067470(int, int);   // 0x0000000140067470
void SetStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
void sub_00000001400E0330(Unit* pUnit, int nX, int nValue);   // 0x00000001400E0330
#pragma pack(push, 1)
struct Packet1400E0B40
{
    unsigned char nHeader;
    unsigned short nX;
    unsigned short nY;
    int nUnitId;
    int nValue;
};
#pragma pack(pop)

// Applies the packet to the unit it names, if that unit exists.
// 0x00000001400E0B40
void sub_00000001400E0B40(Packet1400E0B40* pPacket)
{
    int nValue = pPacket->nValue;
    Unit* pUnit = sub_0000000140067470(pPacket->nUnitId, 0);
    if (pUnit)
    {
        int nX = pPacket->nX;
        SetStat(pUnit, nX, nValue, pPacket->nY);
        sub_00000001400E0330(pUnit, nX, nValue);
    }
}
