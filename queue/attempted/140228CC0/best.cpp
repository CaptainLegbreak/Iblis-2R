#include <new>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// Non-original explicit observed object initialization prefix and vtable view; allocation extent0x98 is native, no unknown member tail invented.
extern const char g_000000014174D438[]; // 0x000000014174D438
struct Msg_0000000140733420{const void* table;void* field8;char p10[0x10];void* field20;void* field28;char p30[0x18];void* field48;void* field50;void* field58;void* field60;Msg_0000000140733420();};
void sub_00000001407333C0(Msg_0000000140733420*); // 0x00000001407333C0
struct RepeatedPtrField_14015C740{Msg_0000000140733420** data;int index,count,capacity;};
void sub_0000000140A692E0(RepeatedPtrField_14015C740*,int); // 0x0000000140A692E0
inline Msg_0000000140733420::Msg_0000000140733420():table(g_000000014174D438),field8(),field20(),field28(),field48(),field50(),field58(),field60(){sub_00000001407333C0(this);}
// 0x0000000140228CC0
Msg_0000000140733420* sub_0000000140228CC0(RepeatedPtrField_14015C740* pool){if(pool->index<pool->count)return pool->data[pool->index++];if(pool->count==pool->capacity)sub_0000000140A692E0(pool,pool->capacity+1);auto raw=(Msg_0000000140733420*)GetAllocator()->Allocate(0x98,16);Msg_0000000140733420* object=raw?new(raw)Msg_0000000140733420:nullptr;++pool->count;pool->data[pool->index]=object;++pool->index;return object;}
