// Allocates and builds the shared state; it is flagged ready and the call always reports success.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct State_1407E85B0
{
    void* p00;              // 0x00
    void* p08;              // 0x08
    void* p10;              // 0x10
    void* p18;              // 0x18
    void* p20;              // 0x20
    void* p28;              // 0x28
    bool bReady;            // 0x30

    State_1407E85B0() : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0) {}
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern State_1407E85B0* g_0000000141DE8038;   // 0x0000000141DE8038

// 0x00000001407E85B0
bool sub_00000001407E85B0()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x38, 8, 0) : sub_00000001407E2F70(0x38, 8, 0);
    State_1407E85B0* pState = pMemory ? new (pMemory) State_1407E85B0() : 0;
    g_0000000141DE8038 = pState;
    pState->bReady = true;
    return true;
}
