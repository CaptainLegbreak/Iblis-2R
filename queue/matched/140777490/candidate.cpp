// Allocates and builds the shared state; it is flagged ready and the call always reports success.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags) noexcept;   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

struct ModuleList_1407799C0
{
    void* p00;                      // 0x00
    void* p08;                      // 0x08
    void** ppItems;                 // 0x10
    unsigned int nCount;            // 0x18
    unsigned int n1C;               // 0x1C
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    bool bReady;                    // 0x30

    ModuleList_1407799C0() : p00(nullptr), p08(nullptr), ppItems(nullptr), nCount(0), n1C(0), p20(nullptr), p28(nullptr) {}
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// static (non-original): link-time code generation knew that no pointer reaches this global.
static ModuleList_1407799C0* g_0000000141CF8E28;   // 0x0000000141CF8E28

// 0x0000000140777490
bool sub_0000000140777490()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x38, 8, 0) : sub_0000000140771E50(0x38, 8, 0);
    ModuleList_1407799C0* pState = pMemory ? new (pMemory) ModuleList_1407799C0() : nullptr;
    g_0000000141CF8E28 = pState;
    pState->bReady = true;
    return true;
}
