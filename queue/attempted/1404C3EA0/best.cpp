#include <intrin.h>
typedef void(*Fn)();
extern Fn g_0000000141EDE3E8; // 0x0000000141EDE3E8
extern int g_00000001419E94F4; // 0x00000001419E94F4
extern int g_00000001419E8F44; // 0x00000001419E8F44
extern unsigned g_0000000141F6CA48; // 0x0000000141F6CA48
// non-original physical call adapter: setter's canonical erased void() callback is invoked at this entry with an integer argument/result, as established by its call setup.
static inline int Translate_4C3EA0(Fn fn,int value){return reinterpret_cast<int(*)(int)>(fn)(value);}
// non-original ordinary scalar normalization boundary; retains exact sentinel semantics.
static inline void Normalize_4C3EA0(int input,int&result){result=0;if(input!=-1)result=input;}
// 0x00000001404C3EA0
int sub_00000001404C3EA0(){int result=0;int value=g_00000001419E94F4;Fn fn=g_0000000141EDE3E8;if(value==-1){int fallback=g_00000001419E8F44;if(fn){fallback=Translate_4C3EA0(fn,fallback);fn=g_0000000141EDE3E8;}Normalize_4C3EA0(fallback,value);}if(fn)value=Translate_4C3EA0(fn,value);int code;Normalize_4C3EA0(value,code);switch(code){
case 1:result=2;break;
case 2:case 10:result=1;break;
case 3:result=3;break;
case 4:result=5;break;
case 5:result=7;break;
case 6:result=10;break;
case 7:result=11;break;
case 8:result=8;break;
case 9:result=9;break;
case 11:result=6;break;
case 12:result=4;break;
case 0:_ReadWriteBarrier();break;default:break;}g_0000000141F6CA48=result;return result;}
