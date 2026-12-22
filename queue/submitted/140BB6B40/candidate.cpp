#include <intrin.h>
struct HWND__;
extern "C" __declspec(dllimport) int SystemParametersInfoW(unsigned,unsigned,void*,unsigned);
void sub_0000000140BB5890(HWND__*,bool); // 0x0000000140BB5890
void sub_0000000140BB57A0(void*,int,int,int,void*); // 0x0000000140BB57A0
extern int g_0000000141F2E660; // 0x0000000141F2E660
extern int g_0000000141F26654; // 0x0000000141F26654
extern bool g_0000000141F2E665; // 0x0000000141F2E665
extern bool g_0000000141F2E667; // 0x0000000141F2E667
extern int g_0000000141F2E678; // 0x0000000141F2E678
struct Reset16_140BB6B40{unsigned long long a,b;};
extern Reset16_140BB6B40 g_0000000141F2E698; // 0x0000000141F2E698
extern Reset16_140BB6B40 g_0000000141F2E6A8; // 0x0000000141F2E6A8
// 0x0000000140BB6B40
void sub_0000000140BB6B40(HWND__*window,bool mode){if(g_0000000141F2E665!=mode){g_0000000141F2E665=mode;g_0000000141F2E678=0;Reset16_140BB6B40 reset{};g_0000000141F2E698=reset;g_0000000141F2E6A8=reset;
if (mode)
{
    SystemParametersInfoW(0x71,0,reinterpret_cast<void*>(static_cast<long long>(g_0000000141F2E660)),0);
}
else
{
SystemParametersInfoW(0x71,0,reinterpret_cast<void*>(static_cast<long long>(g_0000000141F26654)),0);
}if(!g_0000000141F2E667)sub_0000000140BB5890(window,mode);sub_0000000140BB57A0(window,(int)7,(int)(g_0000000141F2E665!=0),(int)0,nullptr);}}
