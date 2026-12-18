struct D2UnitStrc;

#pragma pack(push, 1)
struct sub_0000000140129E60_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned char nUnitType;                         // +0x01
    int nUnitId;                                     // +0x02
};
#pragma pack(pop)

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
void sub_000000014009B360(D2UnitStrc* pUnit, int a2);   // 0x000000014009B360
void sub_0000000140078D20_DeleteLock();   // 0x0000000140078D20
// iblis: differs 0x140078D20 is a folded body shared by several functions; this caller passes nothing

// 0x0000000140129E60
void sub_0000000140129E60(sub_0000000140129E60_Packet* pPacket)
{
    D2UnitStrc* pUnit = sub_000000014009A5D0_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (pUnit)
    {
        sub_000000014009B360(pUnit, 0);
    }

    sub_0000000140078D20_DeleteLock();
}
