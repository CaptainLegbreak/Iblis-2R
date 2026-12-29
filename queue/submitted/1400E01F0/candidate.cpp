struct Unit_1400E01F0
{
    char pad000[0x124];
    unsigned int dwFlags;                   // 0x124
};
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
Unit_1400E01F0* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
bool sub_0000000140090E20(bool bA, bool bB);   // 0x0000000140090E20
void sub_00000001401465F0();   // 0x00000001401465F0
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
void sub_0000000140159430();   // 0x0000000140159430
void sub_00000001401655A0();   // 0x00000001401655A0

#pragma pack(push, 1)
struct Packet_1400E01F0
{
    unsigned char nId;                      // 0x00
    unsigned char nType;                    // 0x01
    int nUnitId;                   // 0x02
};
#pragma pack(pop)
static __forceinline Unit_1400E01F0* FindUnit(int nId, int nType) { return sub_0000000140067470(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType); }
static __forceinline void SetFlag(Unit_1400E01F0* pUnit, unsigned int dwFlag) { pUnit->dwFlags |= dwFlag; }
static __forceinline void ClosePanel() { sub_00000001400909B0(8, 0); }
static __forceinline void StopTalk() { sub_000000014014DB10(g_0000000141DEBCEC); }
static __forceinline void EndUnit(unsigned char nType, int nUnitId)
{
    Unit_1400E01F0* pUnit = nullptr;
    if (nType < 6)
        pUnit = FindUnit(nUnitId, nType);
    switch (nType)
    {
    case 1:
        if (pUnit)
            SetFlag(pUnit, 2);
        if (g_0000000141DEBC34 == 1)
        {
            g_0000000141DEBC30 = false;
            g_0000000141DEBC34 = 0;
            StopTalk();
            ClosePanel();
        }
        else if (g_0000000141DEBC34 >= 2 && g_0000000141DEBC34 <= 5)
        {
            sub_00000001400909B0(11, 0);
            g_0000000141DEBC34 = 0;
            StopTalk();
            ClosePanel();
            sub_0000000140159430();
        }
        else if (g_0000000141DEBC34 == 6)
            sub_00000001401655A0();
        else if (g_0000000141DEBC30)
        {
            g_0000000141DEBC30 = false;
            g_0000000141DEBC34 = 0;
            StopTalk();
            ClosePanel();
        }
        sub_00000001401465F0();
        g_0000000141DEBC34 = 0;
        break;
    case 2:
        sub_0000000140090E20(true, false);
        break;
    case 4:
        sub_0000000140090E20(true, false);
        break;
    case 6:
        sub_0000000140090E20(true, false);
        break;
    }
}

// A unit is done with the player: ends the talk or the trade with it, or closes the panel it opened.
// 0x00000001400E01F0
void sub_00000001400E01F0(const Packet_1400E01F0* pPacket)
{
    EndUnit(pPacket->nType, pPacket->nUnitId);
}
