struct Unit
{
    unsigned char reserved[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
void sub_000000014007D0D0(int nVersion, unsigned char nKind, int nFirst, int nSecond, int nThird);   // 0x000000014007D0D0

#pragma pack(push, 1)
struct Packet_1400F9FA0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nKind;                    // 0x01
    int nFirst;                             // 0x02
    unsigned short nThird;                  // 0x06
    int nSecond;                            // 0x08
};
#pragma pack(pop)

// Passes the packet's fields on, with the table version of the local player (or the default version when there is none).
// 0x00000001400F9FA0
void sub_00000001400F9FA0(const Packet_1400F9FA0* pPacket)
{
    int nFirst = pPacket->nFirst;
    int nSecond = pPacket->nSecond;
    unsigned short nThird = pPacket->nThird;
    int nVersion;
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (!pPlayer)
            nVersion = 0;
        else
            nVersion = pPlayer->tableIndex;
    }
    else
    {
        nVersion = g_0000000141D67CD0;
    }
    sub_000000014007D0D0(nVersion, pPacket->nKind, nFirst, nSecond, nThird);
}
