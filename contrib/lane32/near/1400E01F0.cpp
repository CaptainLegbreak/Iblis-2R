struct Unit
{
    char pad000[0x124];
    unsigned int dwFlags124;                // 0x124
};
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
bool sub_0000000140090E20(bool bA, bool bB);              // 0x0000000140090E20
void sub_00000001400909B0(int, int);                      // 0x00000001400909B0
void sub_000000014014DB10(int);                           // 0x000000014014DB10
void sub_0000000140159430();                              // 0x0000000140159430
void sub_00000001401655A0();                              // 0x00000001401655A0
void sub_00000001401465F0();                              // 0x00000001401465F0
extern int g_0000000141DEBC34;    // 0x0000000141DEBC34
extern int g_0000000141DEBCEC;    // 0x0000000141DEBCEC
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30

#pragma pack(push, 1)
struct Packet_1400E01F0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline void Reset_1400E01F0()
{
    g_0000000141DEBC30 = false;
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
}

// 0x00000001400E01F0
void sub_00000001400E01F0(Packet_1400E01F0* pPacket)
{
    const unsigned char nType = pPacket->nUnitType;
    const int nUnitId = pPacket->nUnitId;
    Unit* pUnit = nullptr;
    if (nType < 6)
        pUnit = GetUnit_140067470(nUnitId, nType);
    switch (nType)
    {
    case 1:
    {
        if (pUnit)
            pUnit->dwFlags124 |= 2;
        int nState = g_0000000141DEBC34;
        if (nState == 1)
        {
            goto reset;
        }
        else if (static_cast<unsigned int>(nState - 2) <= 3)
        {
            sub_00000001400909B0(0xB, 0);
            g_0000000141DEBC34 = 0;
            sub_000000014014DB10(g_0000000141DEBCEC);
            sub_00000001400909B0(8, 0);
            sub_0000000140159430();
        }
        else if (nState == 6)
        {
            sub_00000001401655A0();
        }
        else if (g_0000000141DEBC30)
        {
        reset:
            Reset_1400E01F0();
        }
        sub_00000001401465F0();
        g_0000000141DEBC34 = 0;
        break;
    }
    case 2:
    case 4:
    case 6:
        sub_0000000140090E20(true, false);
        break;
    }
}
