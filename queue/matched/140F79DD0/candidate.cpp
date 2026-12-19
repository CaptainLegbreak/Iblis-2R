typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
extern const char g_00000001417B3210[]; // 0x00000001417B3210
// Non-original explicit two-register fallback ABI cast: native passes flags0, verified defaultcallee only consumes first argument.
inline void Free_F79DD0(void*& p){if(p){if(g_0000000141DE7278)g_0000000141DE7278(p,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p,0);p=0;}}
struct Owner_F79DD0{const void* table;char pad8[16];void* p18;char pad20[8];void* p28;char pad30[8];void* p38;char pad40[0x28];void* p68;};
// Releases four allocations and installs the observed base table.
// 0x0000000140F79DD0
void sub_0000000140F79DD0(Owner_F79DD0* p){Free_F79DD0(p->p68);Free_F79DD0(p->p38);Free_F79DD0(p->p28);Free_F79DD0(p->p18);p->table=g_00000001417B3210;}
