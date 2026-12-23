struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_000000014098C480Strc{void* pData;unsigned long long nSize;long long nCapacity;char unknown18[0x120-0x18];void* pBuffer;char unknown128[12];long volatile nRefCount;};
struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern _RTL_SRWLOCK g_0000000141E508E8;   // 0x0000000141E508E8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E50850; // 0x0000000141E50850
// iblis: differs this global is the canonical block-pool object; only its address is passed.


struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// 0x000000014098C480
void sub_000000014098C480(sub_000000014098C480Strc* p){if(_InterlockedExchangeAdd(&p->nRefCount,-1)==1&&p){if(p->pBuffer)sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 16, p->pBuffer);if(p->nCapacity>=0){void* mem=p->pData;sub_0000000140BB4BD0()->Free(mem);p->pData=nullptr;}AcquireSRWLockExclusive(&g_0000000141E508E8);sub_0000000140BC8180(&g_0000000141E50850,reinterpret_cast<char*>(p));ReleaseSRWLockExclusive(&g_0000000141E508E8);}}
