typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
extern const char g_00000001416C5C00[]; // 0x00000001416C5C00
// Non-original explicit two-register fallback ABI cast: native passes flags0, verified defaultcallee only consumes first argument.
inline void Free_F79DD0(void*& p){if(p){if(g_0000000141CF8068)g_0000000141CF8068(p,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p,0);p=0;}}
struct Owner_F79DD0{const void* table;char pad8[16];void* p18;char pad20[8];void* p28;char pad30[8];void* p38;char pad40[0x28];void* p68;};
// Releases four allocations and installs the observed base table.
// 0x0000000140EF5AA0
void sub_0000000140EF5AA0(Owner_F79DD0* p){Free_F79DD0(p->p68);Free_F79DD0(p->p38);Free_F79DD0(p->p28);Free_F79DD0(p->p18);p->table=g_00000001416C5C00;}
