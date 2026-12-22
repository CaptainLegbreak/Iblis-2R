typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
// Non-original explicit two-register fallback ABI cast: native passes flags0, verified defaultcallee only consumes first argument.
inline void Free_F79DD0(void*& p){if(p){if(g_0000000141DE7278)g_0000000141DE7278(p,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p,0);p=0;}}
struct Owner_1410D2580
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
// 0x00000001410D2580
void sub_00000001410D2580(Owner_1410D2580* p)
{
    Free_F79DD0(p->p30);
    Free_F79DD0(p->p20);
    Free_F79DD0(p->p40);
    p->n28 = 0;
    p->n18 = 0;
}
