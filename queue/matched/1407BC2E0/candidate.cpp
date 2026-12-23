#include <intrin.h>
struct IAllocator { virtual void Slot0(); virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern IAllocator* g_pAllocator; // 0x0000000141F2E780
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
inline IAllocator* GetAllocator(){IAllocator* p=g_pAllocator;if(!p){g_DefaultAllocator.pVtbl=g_0000000141788AB8;p=(IAllocator*)&g_DefaultAllocator;g_pAllocator=p;}return p;}
struct Array_1407BBD10;
void sub_00000001407BBD10(Array_1407BBD10*); // 0x00000001407BBD10
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
struct HashTable_1407BB4E0;
int sub_00000001407BB4E0(HashTable_1407BB4E0* pTable, const unsigned int* pKey);   // 0x00000001407BB4E0
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
struct Object_1407BC2E0 { char unk0[0x18]; void* p18; long long n20; char list28[0x10]; char array38[0x18]; };
// 0x00000001407BC2E0
void sub_00000001407BC2E0(Object_1407BC2E0* pThis)
{
 void* pManager=((void*)sub_00000001407B9990());
 EnterCriticalSection(pManager);
 sub_00000001407BB4E0((HashTable_1407BB4E0*)((char*)pManager+0x28), (const unsigned int*)pThis->list28);
 void* pCounterManager=((void*)sub_00000001407B9990());
 _InterlockedExchangeAdd64((volatile long long*)((char*)pCounterManager+0x168),-pThis->n20);
 LeaveCriticalSection(pManager);
 void* pMemory=pThis->p18; if(pMemory){GetAllocator()->Free(pMemory);pThis->p18=nullptr;}
 sub_00000001407BBD10((Array_1407BBD10*)pThis->array38);
}

