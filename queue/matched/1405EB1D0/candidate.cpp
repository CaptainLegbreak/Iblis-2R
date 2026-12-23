
#include <new>
#include <string.h>
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E16AB0;   // 0x0000000141E16AB0
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141E16B48; // 0x0000000141E16B48
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Object_1405EB1D0{char* pData;unsigned long long nSize,nCapacity;char aBuffer[192];void* pD8;void* pE0;void* pE8;void* pF0;bool bF8;char tail[7];Object_1405EB1D0(){memset(aBuffer+1,0,sizeof(aBuffer)-1);memset(tail,0,sizeof(tail));nSize=0;pData=aBuffer;pData[0]=0;nCapacity=0x800000000000009AULL;pD8=nullptr;pE0=nullptr;pE8=nullptr;pF0=nullptr;bF8=false;}};
// 0x00000001405EB1D0
Object_1405EB1D0* sub_00000001405EB1D0(){AcquireSRWLockExclusive(&g_0000000141E16B48);void* p=sub_0000000140BC8000(reinterpret_cast<sub_0000000140BC7BB0_Object*>((char*)&g_0000000141E16AB0));ReleaseSRWLockExclusive(&g_0000000141E16B48);return new(p)Object_1405EB1D0;}
