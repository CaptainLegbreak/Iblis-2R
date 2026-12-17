#include <new>
#include <atomic>
struct IAllocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator_139F520(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
extern const char g_000000014180C688[]; // 0x000000014180C688
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890(){nSize=0;pData=aBuffer;nCapacity=0x800000000000000full;pData[0]=0;}};
// Non-original observed packed dword payload: only demonstrated fields are initialized.
struct Base_139F520{const void* table;Base_139F520(){table=g_000000014180C688;}};
struct Message_139F520:Base_139F520{String_140035890 text;std::atomic<unsigned int> first;unsigned int values[5];bool enabled;char pad49[3];unsigned int tail[2];Message_139F520(){values[0]=0;values[1]=0;values[2]=0;values[3]=0;values[4]=0;enabled=false;tail[0]=0;tail[1]=0;std::atomic_init(&first,0u);}};
struct Owner_139F520{char prefix[0x30];unsigned int flags;char pad34[0x2c];Message_139F520* value;};
// Lazily creates the flagged message, retaining null if allocation fails.
// 0x000000014139F520
Message_139F520* sub_000000014139F520(Owner_139F520* p){p->flags|=0x40;if(!p->value){void* memory=GetAllocator_139F520()->Alloc(88,16);p->value=memory?new(memory)Message_139F520:nullptr;}return p->value;}

