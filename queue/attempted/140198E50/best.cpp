// Trade screen: keeps the gold amount asked for, capped at the player's gold (stat 14), then refreshes the trade
// state as 0x140195280 does.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A growable array; the top bit of the capacity is set while the memory is not its own.
struct Array_140198E50
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140198E50() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~Array_140198E50()
    {
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct TradeState_140198E50
{
    bool bMine;                             // 0x00
    bool bOther;                            // 0x01
    bool bChanged;                          // 0x02
};

__declspec(noalias) void sub_0000000140193440(Array_140198E50* pItems);   // 0x0000000140193440
__declspec(noalias) bool sub_0000000140192810(TradeState_140198E50* pState, Array_140198E50* pItems);   // 0x0000000140192810
__declspec(noalias) void sub_00000001401926F0();   // 0x00000001401926F0
__declspec(noalias) void sub_00000001400F8DE0(void*, unsigned long long, bool*);   // 0x00000001400F8DE0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_0000000141EDB09C;   // 0x0000000141EDB09C

struct StatList;
struct StatRecord;
struct Unit
{
    char pad000[0x88];
    StatList* stats;                        // 0x88
    char pad090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*); // 0x0000000140250F10
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
extern unsigned int g_0000000141EDB0A4;   // 0x0000000141EDB0A4

// 0x0000000140198E50
void sub_0000000140198E50(unsigned int nGold)
{
    unsigned int nAmount = 0;
    Unit* pPlayer = sub_0000000140073B10(g_0000000141EBE5EC);
    if (pPlayer && pPlayer->stats)
    {
        StatRecord* pRecord = sub_00000001400F94C0(pPlayer->tableIndex, 14);
        if (pRecord)
        {
            nAmount = GetTotal(pPlayer->stats, 14 << 16, pRecord);
            if (nGold < nAmount)
                nAmount = nGold;
        }
    }
    g_0000000141EDB0A4 = nAmount;

    TradeState_140198E50 tState;
    tState.bMine = false;
    tState.bOther = false;
    tState.bChanged = false;
    Array_140198E50 tItems;
    sub_0000000140193440(&tItems);
    if (sub_0000000140192810(&tState, &tItems))
    {
        if (tState.bMine || tState.bChanged)
        {
            g_0000000141EDB09C = GetTickCount() + 10000;
            tState.bMine = true;
            sub_00000001400F8DE0(g_0000000141EF6918, 0x92290AB1A63553B9ull, &tState.bMine);
            tState.bMine = false;
            sub_00000001400F8DE0(g_0000000141EF6918, 0x69D7B777A08F2E84ull, &tState.bMine);
        }
    }
    else
        sub_00000001401926F0();
}
