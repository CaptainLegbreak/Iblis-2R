#include <setjmpex.h>
extern "C" int _setjmpex(jmp_buf); // 0x000000014151C370
// iblis: differs _setjmpex is the compiler runtime spelling of the verified __intrinsic_setjmpex entry.
extern "C" __declspec(dllimport) int IsDebuggerPresent();
extern "C" __declspec(dllimport) void RaiseException(unsigned long,unsigned long,unsigned long,const unsigned long long*);
#define D2_NORETURN __declspec(noreturn)
D2_NORETURN void sub_00000001414E11D0(void*,int); // 0x00000001414E11D0
// iblis: differs the verified body tails to __longjmp_internal and never returns; retained this semantic noreturn attribute.
struct ThreadName_140B4CE40{unsigned long nType;const char* szName;unsigned long nThread,nFlags;};
// 0x0000000140B4CE40
void sub_0000000140B4CE40(const char* szName)
{
 if(IsDebuggerPresent()){
  jmp_buf tEnv;
  if(setjmp(tEnv)==0){
   ThreadName_140B4CE40 tInfo;tInfo.nType=0x1000;tInfo.szName=szName;tInfo.nThread=-1;tInfo.nFlags=0;
   __try{RaiseException(0x406D1388,0,3,(const unsigned long long*)&tInfo);}
   __except(1){}
   sub_00000001414E11D0(tEnv,1);
  }
 }
}




