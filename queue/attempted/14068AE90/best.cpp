// Allocates a 0x2820-byte scroll bar (4-byte aligned) and constructs it: the base (0x140680400), its own vtable and
// timing values (step 10, delay 1000, repeat 100, max 5000), then its up and down buttons.
class Allocator_000000014068AE90
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141740528[];   // 0x0000000141740528
extern const char g_0000000141740A18[];   // 0x0000000141740A18

void* sub_000000014066CA40(void* pThis, void* pArg1, void* pArg2);   // 0x000000014066CA40
void* sub_0000000140680400(void* pThis, void* pArg1, void* pArg2);   // 0x0000000140680400

struct UIAlloc_14068AE90 {};
inline void* operator new(unsigned long long nSize, UIAlloc_14068AE90) noexcept
{
    return reinterpret_cast<Allocator_000000014068AE90*>(g_0000000141A87F18)->Alloc(nSize, 4);
}
inline void operator delete(void*, UIAlloc_14068AE90) noexcept {}

struct Button_14068AE90
{
    const void* pVtbl;
    char pad8[0xA80];
    long long nA88;

    Button_14068AE90(const char* szName, void* pParent)
    {
        sub_000000014066CA40(this, (void*)szName, pParent);
        pVtbl = g_0000000141740528;
        nA88 = 200;
    }
};

struct Base_14068AE90
{
    const void* pVtbl;
    char pad0008[0x12C0];

    Base_14068AE90(void* pArg1, void* pArg2)
    {
        sub_0000000140680400(this, pArg1, pArg2);
        pVtbl = g_0000000141740A18;
    }
};

struct ScrollBar_14068AE90
{
    Base_14068AE90 tBase;                   // 0x0000
    long long n12C8 = 0;                    // 0x12C8
    int n12D0 = 1;                          // 0x12D0
    int nStep = 10;                         // 0x12D4
    int nDelay = 1000;                      // 0x12D8
    int nRepeat = 100;                      // 0x12DC
    int nMax = 5000;                        // 0x12E0
    char pad12E4[4];
    bool b12E8 = false;                     // 0x12E8
    int n12EC = 0;                          // 0x12EC
    short n12F0 = 0;                        // 0x12F0
    char pad12F2[0xE];
    Button_14068AE90 tUp;                   // 0x1300
    Button_14068AE90 tDown;                 // 0x1D90

    ScrollBar_14068AE90(void* pArg1, void* pArg2)
        : tBase(pArg1, pArg2), tUp("ScrollUpButton", this), tDown("ScrollDownButton", this)
    {
    }
};

// 0x000000014068AE90
ScrollBar_14068AE90* sub_000000014068AE90(void* pUnused, void* pArg1, void* pArg2)
{
    return new (UIAlloc_14068AE90{}) ScrollBar_14068AE90(pArg1, pArg2);
}
