struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Interface{virtual void Destroy(unsigned);virtual void Slot1();virtual void Stop();};
extern Interface* g_0000000141EBC390; // 0x0000000141EBC390
extern void* g_0000000141E0F808; // 0x0000000141E0F808
struct Member_140079D20 {
~Member_140079D20(); // 0x0000000140085E30
// iblis: differs actual one-this destructor entry is proven by matched079D20/5D0CC0; older 25-unit four-formal passthrough model has unused register positions never set here.
};
void sub_0000000141149A00(); // 0x0000000141149A00
void sub_000000014112DB60(); // 0x000000014112DB60
// Non-original shutdown view, actual reload/clear ownership phases aroundopaquevirtual/middlewarecalls.
// 0x0000000140C368C0
void sub_0000000140C368C0()
{if(g_0000000141EBC390){g_0000000141EBC390->Stop();auto object=g_0000000141EBC390;g_0000000141EBC390=nullptr;if(object)object->Destroy(1);}if(g_0000000141E0F808){sub_0000000141149A00();auto object=g_0000000141E0F808;if(object){reinterpret_cast<Member_140079D20*>(object)->~Member_140079D20();GetAllocator()->Free(object);}g_0000000141E0F808=nullptr;}sub_000000014112DB60();}

