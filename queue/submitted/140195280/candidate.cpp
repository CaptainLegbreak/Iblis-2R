// Trade screen: reads the trade state; when either side has something to show, sets the trade-pending timer (10 s
// from now) and flashes the two UI flags on, then off; when the read fails, resets the trade screen.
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
struct Array_140195280
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140195280() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~Array_140195280()
    {
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct TradeState_140195280
{
    bool bMine;                             // 0x00
    bool bOther;                            // 0x01
    bool bChanged;                          // 0x02
};

__declspec(noalias) void sub_0000000140193440(Array_140195280* pItems);   // 0x0000000140193440
__declspec(noalias) bool sub_0000000140192810(TradeState_140195280* pState, Array_140195280* pItems);   // 0x0000000140192810
__declspec(noalias) void sub_00000001401926F0();   // 0x00000001401926F0
__declspec(noalias) void sub_00000001400F8DE0(void*, unsigned long long, bool*);   // 0x00000001400F8DE0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_0000000141EDB09C;   // 0x0000000141EDB09C

// 0x0000000140195280
void sub_0000000140195280()
{
    TradeState_140195280 tState;
    tState.bMine = false;
    tState.bOther = false;
    tState.bChanged = false;
    Array_140195280 tItems;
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
