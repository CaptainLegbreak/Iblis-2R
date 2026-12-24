struct Point{int unknown,x,y;};struct UI{char unknown[0xB8];bool active;char gap[0xD0-0xB9];void* panel;};
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern int g_0000000141DEBB34; // 0x0000000141DEBB34
extern char g_0000000141DCF25F; // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C; // 0x0000000141DEBB2C
extern unsigned char g_0000000141DEBB2D; // 0x0000000141DEBB2D
extern bool g_0000000141DEBB2F; // 0x0000000141DEBB2F
extern bool g_0000000141D39C9A; // 0x0000000141D39C9A
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
void sub_0000000140133C20(int,int); // 0x0000000140133C20
void sub_00000001405ED370(void*,bool); // 0x00000001405ED370
// Non-original selected read-only mode-flag snapshot retains the observed byte-value load before the branch.
inline bool ShouldClear(){if(!g_0000000141DCF25F)return false;if((!g_0000000141DEBB2C&&!g_0000000141DEBB2D)||g_0000000141DEBB2F)return true;return *static_cast<volatile bool*>(&g_0000000141D39C9A);}
// Inferred cursor position/visibility update with real global flags, original identities unknown.
// 0x00000001405E3B50
bool sub_00000001405E3B50(const Point*point){bool changed=(*(int*)&g_0000000141DEBB30)!=point->x || g_0000000141DEBB34!=point->y;if(ShouldClear() && !changed)g_0000000141DEBB2C=false;else{g_0000000141DEBB2C=true;if(changed){sub_0000000140133C20(point->x,point->y);if(g_0000000141E076A8)sub_00000001405ED370(g_0000000141E076A8->panel,true);else return false;}}if(g_0000000141E076A8)return g_0000000141E076A8->active;return false;}



