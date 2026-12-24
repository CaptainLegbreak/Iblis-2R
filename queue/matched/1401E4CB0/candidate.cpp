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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// Non-original explicit observed object initialization prefix and vtable view; allocation extent0x98 is native, no unknown member tail invented.
extern const char g_0000000141660878[]; // 0x0000000141660878
struct Msg_00000001406C3720{const void* table;void* field8;char p10[0x10];void* field20;void* field28;char p30[0x18];void* field48;void* field50;void* field58;void* field60;Msg_00000001406C3720();};
void sub_00000001406C36C0(Msg_00000001406C3720*); // 0x00000001406C36C0
struct Array_1409EF5D0{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
Msg_00000001406C3720** data;int index,count,capacity;};
inline Msg_00000001406C3720::Msg_00000001406C3720():table(g_0000000141660878),field8(),field20(),field28(),field48(),field50(),field58(),field60(){sub_00000001406C36C0(this);}
// 0x00000001401E4CB0
Msg_00000001406C3720* sub_00000001401E4CB0(Array_1409EF5D0* pool){if(pool->index<pool->count)return pool->data[pool->index++];if(pool->count==pool->capacity)pool->Reserve(pool->capacity+1);auto raw=(Msg_00000001406C3720*)GetAllocator()->Allocate(0x98,16);Msg_00000001406C3720* object=raw?new(raw)Msg_00000001406C3720:nullptr;++pool->count;pool->data[pool->index]=object;++pool->index;return object;}
