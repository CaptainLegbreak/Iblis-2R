struct Point{int unknown,x,y;};struct UI{char unknown[0xB8];bool active;char gap[0xD0-0xB9];void* panel;};
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs actual two adjacent DWORD coordinates read separately, same as verified15F160; older void* packs pair.
extern int g_0000000141EDADD4; // 0x0000000141EDADD4
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC; // 0x0000000141EDADCC
extern unsigned char g_0000000141EDADCD; // 0x0000000141EDADCD
extern bool g_0000000141EDADCF; // 0x0000000141EDADCF
extern bool g_0000000141E28F1A; // 0x0000000141E28F1A
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
void sub_000000014015F160(int,int); // 0x000000014015F160
void sub_000000014065CCD0(void*,bool); // 0x000000014065CCD0
// Non-original selected read-only mode-flag snapshot retains the observed byte-value load before the branch.
inline bool ShouldClear(){if(!g_0000000141EBE4B7)return false;if((!g_0000000141EDADCC&&!g_0000000141EDADCD)||g_0000000141EDADCF)return true;return *static_cast<volatile bool*>(&g_0000000141E28F1A);}
// Inferred cursor position/visibility update with real global flags, original identities unknown.
// 0x0000000140653420
bool sub_0000000140653420(const Point*point){bool changed=(*(int*)&g_0000000141EDADD0)!=point->x || g_0000000141EDADD4!=point->y;if(ShouldClear() && !changed)g_0000000141EDADCC=false;else{g_0000000141EDADCC=true;if(changed){sub_000000014015F160(point->x,point->y);if(g_0000000141EF6910)sub_000000014065CCD0(g_0000000141EF6910->panel,true);else return false;}}if(g_0000000141EF6910)return g_0000000141EF6910->active;return false;}



