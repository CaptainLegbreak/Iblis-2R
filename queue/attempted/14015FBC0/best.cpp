// Trade screen: keeps the gold amount asked for, capped at the player's gold (stat 14), then refreshes the trade
// state as 0x14015E490 does.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__declspec(noalias) IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A growable array; the top bit of the capacity is set while the memory is not its own.
struct Array_14015FBC0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14015FBC0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~Array_14015FBC0()
    {
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pData);
    }
};

struct TradeState_14015FBC0
{
    bool bMine;                             // 0x00
    bool bOther;                            // 0x01
    bool bChanged;                          // 0x02
};

__declspec(noalias) void sub_000000014015C610(Array_14015FBC0* pItems);   // 0x000000014015C610
__declspec(noalias) bool sub_000000014015BA30(TradeState_14015FBC0* pState, Array_14015FBC0* pItems);   // 0x000000014015BA30
__declspec(noalias) void sub_000000014015B990();   // 0x000000014015B990
__declspec(noalias) void sub_00000001400DCEF0(void*, unsigned long long, bool*);   // 0x00000001400DCEF0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_0000000141DEBE34;   // 0x0000000141DEBE34

struct StatList;
struct StatRecord;
struct Unit
{
    char pad000[0x88];
    StatList* stats;                        // 0x88
    char pad090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*); // 0x000000014020BB70
extern int g_0000000141DD2314;   // 0x0000000141DD2314
extern unsigned int g_0000000141DEBE3C;   // 0x0000000141DEBE3C

// 0x000000014015FBC0
void sub_000000014015FBC0(unsigned int nGold)
{
    unsigned int nAmount = 0;
    Unit* pPlayer = sub_000000014006B290(g_0000000141DD2314);
    if (pPlayer && pPlayer->stats)
    {
        StatRecord* pRecord = sub_00000001400DD5D0(pPlayer->tableIndex, 14);
        if (pRecord)
        {
            nAmount = GetTotal(pPlayer->stats, 14 << 16, pRecord);
            if (nGold < nAmount)
                nAmount = nGold;
        }
    }
    g_0000000141DEBE3C = nAmount;

    TradeState_14015FBC0 tState;
    tState.bMine = false;
    tState.bOther = false;
    tState.bChanged = false;
    Array_14015FBC0 tItems;
    sub_000000014015C610(&tItems);
    if (sub_000000014015BA30(&tState, &tItems))
    {
        if (tState.bMine || tState.bChanged)
        {
            g_0000000141DEBE34 = GetTickCount() + 10000;
            tState.bMine = true;
            sub_00000001400DCEF0(g_0000000141E076B0, 0x92290AB1A63553B9ull, &tState.bMine);
            tState.bMine = false;
            sub_00000001400DCEF0(g_0000000141E076B0, 0x69D7B777A08F2E84ull, &tState.bMine);
        }
    }
    else
        sub_000000014015B990();
}
