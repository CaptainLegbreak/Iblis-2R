#include <intrin.h>
struct HWND__;
extern "C" __declspec(dllimport) int SystemParametersInfoW(unsigned,unsigned,void*,unsigned);
void sub_0000000140B3B920(HWND__*,bool); // 0x0000000140B3B920
void sub_0000000140B3B830(void*,int,int,int,void*); // 0x0000000140B3B830
extern int g_0000000141E3F3F0; // 0x0000000141E3F3F0
extern int g_0000000141E373E4; // 0x0000000141E373E4
extern bool g_0000000141E3F3F5; // 0x0000000141E3F3F5
extern bool g_0000000141E3F3F7; // 0x0000000141E3F3F7
extern int g_0000000141E3F408; // 0x0000000141E3F408
struct Reset16_140B3CAE0{unsigned long long a,b;};
extern Reset16_140B3CAE0 g_0000000141E3F428; // 0x0000000141E3F428
extern Reset16_140B3CAE0 g_0000000141E3F438; // 0x0000000141E3F438
// 0x0000000140B3CAE0
void sub_0000000140B3CAE0(HWND__*window,bool mode){if(g_0000000141E3F3F5!=mode){g_0000000141E3F3F5=mode;g_0000000141E3F408=0;Reset16_140B3CAE0 reset{};g_0000000141E3F428=reset;g_0000000141E3F438=reset;
if (mode)
{
    SystemParametersInfoW(0x71,0,reinterpret_cast<void*>(static_cast<long long>(g_0000000141E3F3F0)),0);
}
else
{
SystemParametersInfoW(0x71,0,reinterpret_cast<void*>(static_cast<long long>(g_0000000141E373E4)),0);
}if(!g_0000000141E3F3F7)sub_0000000140B3B920(window,mode);sub_0000000140B3B830(window,(int)7,(int)(g_0000000141E3F3F5!=0),(int)0,nullptr);}}
