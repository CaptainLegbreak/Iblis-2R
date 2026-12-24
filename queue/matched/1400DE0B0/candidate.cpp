struct Unit
{
    unsigned char reserved[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
void sub_0000000140071AC0(int nVersion, unsigned char nKind, int nFirst, int nSecond, int nThird);   // 0x0000000140071AC0

#pragma pack(push, 1)
struct Packet_1400DE0B0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nKind;                    // 0x01
    int nFirst;                             // 0x02
    unsigned short nThird;                  // 0x06
    int nSecond;                            // 0x08
};
#pragma pack(pop)

// Passes the packet's fields on, with the table version of the local player (or the default version when there is none).
// 0x00000001400DE0B0
void sub_00000001400DE0B0(const Packet_1400DE0B0* pPacket)
{
    int nFirst = pPacket->nFirst;
    int nSecond = pPacket->nSecond;
    unsigned short nThird = pPacket->nThird;
    int nVersion;
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (!pPlayer)
            nVersion = 0;
        else
            nVersion = pPlayer->tableIndex;
    }
    else
    {
        nVersion = g_0000000141C78ABF;
    }
    sub_0000000140071AC0(nVersion, pPacket->nKind, nFirst, nSecond, nThird);
}
