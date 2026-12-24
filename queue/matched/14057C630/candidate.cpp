
#include <new>
#include <string.h>
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D27830;   // 0x0000000141D27830
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141D278C8; // 0x0000000141D278C8
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object*); // 0x0000000140B4DC60
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Object_14057C630{char* pData;unsigned long long nSize,nCapacity;char aBuffer[192];void* pD8;void* pE0;void* pE8;void* pF0;bool bF8;char tail[7];Object_14057C630(){memset(aBuffer+1,0,sizeof(aBuffer)-1);memset(tail,0,sizeof(tail));nSize=0;pData=aBuffer;pData[0]=0;nCapacity=0x800000000000009AULL;pD8=nullptr;pE0=nullptr;pE8=nullptr;pF0=nullptr;bF8=false;}};
// 0x000000014057C630
Object_14057C630* sub_000000014057C630(){AcquireSRWLockExclusive(&g_0000000141D278C8);void* p=sub_0000000140B4DC60(reinterpret_cast<sub_0000000140B4D810_Object*>((char*)&g_0000000141D27830));ReleaseSRWLockExclusive(&g_0000000141D278C8);return new(p)Object_14057C630;}
