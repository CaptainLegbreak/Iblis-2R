#include <intrin.h>
struct IAllocator { virtual void Slot0(); virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
inline IAllocator* GetAllocator(){IAllocator* p=g_pAllocator;if(!p){g_DefaultAllocator.pVtbl=g_000000014169B820;p=(IAllocator*)&g_DefaultAllocator;g_pAllocator=p;}return p;}
struct Array_14074BEF0;
void sub_000000014074BEF0(Array_14074BEF0*); // 0x000000014074BEF0
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
struct HashTable_14074B6C0;
int sub_000000014074B6C0(HashTable_14074B6C0* pTable, const unsigned int* pKey);   // 0x000000014074B6C0
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
struct Object_14074C4C0 { char unk0[0x18]; void* p18; long long n20; char list28[0x10]; char array38[0x18]; };
// 0x000000014074C4C0
void sub_000000014074C4C0(Object_14074C4C0* pThis)
{
 void* pManager=((void*)sub_0000000140749CE0());
 EnterCriticalSection(pManager);
 sub_000000014074B6C0((HashTable_14074B6C0*)((char*)pManager+0x28), (const unsigned int*)pThis->list28);
 void* pCounterManager=((void*)sub_0000000140749CE0());
 _InterlockedExchangeAdd64((volatile long long*)((char*)pCounterManager+0x168),-pThis->n20);
 LeaveCriticalSection(pManager);
 void* pMemory=pThis->p18; if(pMemory){GetAllocator()->Free(pMemory);pThis->p18=nullptr;}
 sub_000000014074BEF0((Array_14074BEF0*)pThis->array38);
}

