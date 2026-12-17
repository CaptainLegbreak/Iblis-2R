#include <cstdlib>
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int);
struct Settings_077F30{char prefix[0x5C];unsigned char state;bool BlocksInput()const{return state==1;}};
extern Settings_077F30* g_0000000141E11688; // 0x0000000141E11688
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern int g_0000000141EBE5EC; // 0x0000000141EBE5EC
extern unsigned char g_0000000141F892A0[]; // 0x0000000141F892A0
void sub_00000001401619A0(); // 0x00000001401619A0
void sub_00000001415B0A60(); // 0x00000001415B0A60
bool sub_00000001400D4F00(void*,int,int); // 0x00000001400D4F00
inline bool BlocksInput(Settings_077F30* settings){return settings&&settings->BlocksInput();}
struct InitToken{InitToken(){sub_00000001401619A0();std::atexit(sub_00000001415B0A60);}};
// non-original: Win64 integer result view uses only documented low16 bit15; upper result bits cannot affect the masked answer, canonical SHORT import declaration retained.
// non-original: initializer-token view retains actual init/registered cleanup; physical settings-byte view does not invent unverified canonical members.
// 0x000000014016A2B0
bool sub_000000014016A2B0(){if(BlocksInput(g_0000000141E11688))return false;if(g_0000000141EBE4B7){static InitToken initialized;return sub_00000001400D4F00(g_0000000141F892A0,g_0000000141EBE5EC,0x400);}return (reinterpret_cast<int(__stdcall*)(int)>(GetKeyState)(0x10)>>15)&1;}



