// Allocates and builds the shared state; it is flagged ready and the call always reports success.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct State_140777490
{
    void* p00;              // 0x00
    void* p08;              // 0x08
    void* p10;              // 0x10
    void* p18;              // 0x18
    void* p20;              // 0x20
    void* p28;              // 0x28
    bool bReady;            // 0x30

    State_140777490() : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0) {}
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern State_140777490* g_0000000141CF8E28;   // 0x0000000141CF8E28

// 0x0000000140777490
bool sub_0000000140777490()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x38, 8, 0) : sub_0000000140771E50(0x38, 8, 0);
    State_140777490* pState = pMemory ? new (pMemory) State_140777490() : 0;
    g_0000000141CF8E28 = pState;
    pState->bReady = true;
    return true;
}
