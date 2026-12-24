struct Buffer_14015A320
{
    void* pData;            // 0x00
    void* pEnd;             // 0x08
    void* pCapacity;        // 0x10
};

struct Slot_14015A320
{
    int nId;                    // 0x00
    int nCount;                 // 0x04
    int nTotal;                 // 0x08
    int nPad0C;                 // 0x0C
    Buffer_14015A320 tBuffer;   // 0x10
};

struct Unit;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_000000014015E0C0(void* pUnit, char nType, void* pTarget);   // 0x000000014015E0C0
extern bool g_0000000141D256F0;   // 0x0000000141D256F0
extern Slot_14015A320 g_0000000141D256A0[2];   // 0x0000000141D256A0
extern int g_PlayerIndex;   // 0x0000000141DD2314

// 0x000000014015E130
void sub_000000014015E130()
{
    if (g_0000000141D256F0 && g_0000000141D256A0[1].nId == -1 && g_0000000141D256A0[0].nId != -1)
    {
        Unit* pTarget = sub_0000000140067470(g_0000000141D256A0[0].nId, 0);
        if (pTarget)
            sub_000000014015E0C0(sub_000000014006B290(g_PlayerIndex), 8, pTarget);
    }
}
