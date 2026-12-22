struct Unit
{
    char pad000[0x124];
    unsigned int dwFlags124;                // 0x124
};
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
bool sub_00000001400A1550(bool bA, bool bB);              // 0x00000001400A1550
void sub_00000001400A1070(int, int);                      // 0x00000001400A1070
void sub_000000014017FEB0(int);                           // 0x000000014017FEB0
void sub_0000000140190110();                              // 0x0000000140190110
void sub_00000001401A2C30();                              // 0x00000001401A2C30
void sub_0000000140175230();                              // 0x0000000140175230
extern int g_0000000141EDAEA4;    // 0x0000000141EDAEA4
extern int g_0000000141EDAF5C;    // 0x0000000141EDAF5C
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0

#pragma pack(push, 1)
struct Packet_1400FC530
{
    unsigned char nCommand;                 // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline void Reset_1400FC530()
{
    g_0000000141EDAEA0 = false;
    g_0000000141EDAEA4 = 0;
    sub_000000014017FEB0(g_0000000141EDAF5C);
    sub_00000001400A1070(8, 0);
}

// 0x00000001400FC530
void sub_00000001400FC530(Packet_1400FC530* pPacket)
{
    int nType = pPacket->nUnitType;
    Unit* pUnit = nType < 6 ? sub_000000014006DD30(pPacket->nUnitId, nType) : 0;
    switch (nType)
    {
    case 1:
    {
        if (pUnit)
            pUnit->dwFlags124 |= 2;
        int nState = g_0000000141EDAEA4;
        if (nState == 1)
        {
            goto reset;
        }
        else if (static_cast<unsigned int>(nState - 2) <= 3)
        {
            sub_00000001400A1070(0xB, 0);
            g_0000000141EDAEA4 = 0;
            sub_000000014017FEB0(g_0000000141EDAF5C);
            sub_00000001400A1070(8, 0);
            sub_0000000140190110();
        }
        else if (nState == 6)
        {
            sub_00000001401A2C30();
        }
        else if (g_0000000141EDAEA0)
        {
        reset:
            Reset_1400FC530();
        }
        sub_0000000140175230();
        g_0000000141EDAEA4 = 0;
        break;
    }
    case 2:
    case 4:
    case 6:
        sub_00000001400A1550(true, false);
        break;
    }
}
