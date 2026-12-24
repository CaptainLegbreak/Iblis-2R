typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
// Non-original explicit two-register fallback ABI cast: native passes flags0, verified defaultcallee only consumes first argument.
inline void Free_F79DD0(void*& p){if(p){if(g_0000000141CF8068)g_0000000141CF8068(p,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p,0);p=0;}}
struct Owner_14104E2B0
{
    char pad00[0x18];
    int n18;                        // 0x18
    void* p20;                      // 0x20
    int n28;                        // 0x28
    void* p30;                      // 0x30
    char pad38[8];
    void* p40;                      // 0x40
};

// Releases three allocations and clears the two counts.
// 0x000000014104E2B0
void sub_000000014104E2B0(Owner_14104E2B0* p)
{
    Free_F79DD0(p->p30);
    Free_F79DD0(p->p20);
    Free_F79DD0(p->p40);
    p->n28 = 0;
    p->n18 = 0;
}
