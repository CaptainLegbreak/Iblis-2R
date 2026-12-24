struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_00000001409198E0Strc{void* pData;unsigned long long nSize;long long nCapacity;char unknown18[0x120-0x18];void* pBuffer;char unknown128[12];long volatile nRefCount;};
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern _RTL_SRWLOCK g_0000000141D61638;   // 0x0000000141D61638
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D615A0; // 0x0000000141D615A0


struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// 0x00000001409198E0
void sub_00000001409198E0(sub_00000001409198E0Strc* p){if(_InterlockedExchangeAdd(&p->nRefCount,-1)==1&&p){if(p->pBuffer)sub_00000001409A3300(&g_0000000141C1D818, 16, p->pBuffer);if(p->nCapacity>=0){void* mem=p->pData;sub_0000000140B3AC60()->Free(mem);p->pData=nullptr;}AcquireSRWLockExclusive(&g_0000000141D61638);sub_0000000140B4DDE0(&g_0000000141D615A0,reinterpret_cast<char*>(p));ReleaseSRWLockExclusive(&g_0000000141D61638);}}
