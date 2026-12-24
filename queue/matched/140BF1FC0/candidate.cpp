struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();virtual void Slot3();virtual void Free(void*);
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

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Element_140BF2890;
void sub_0000000140BF2890(Element_140BF2890*,Element_140BF2890*); // 0x140BF2890
extern const char g_0000000141645A60[]; // 0x141645A60
struct Object_140BF1FC0{const void*vtbl;char pad[40];Element_140BF2890*data;long long count,capacity;~Object_140BF1FC0(){sub_0000000140BF2890(data,(Element_140BF2890*)((char*)data+count*112));if(capacity>=0){auto memory=data;sub_0000000140B3AC60()->Free(memory);data=nullptr;}vtbl=g_0000000141645A60;}};
// non-original: inferred object destructor and named engine delete adapter.
inline void Delete_140BF1FC0(void*p){auto a=GetAllocator();if(p)a->Free(p);}
// 0x140BF1FC0
Object_140BF1FC0*sub_0000000140BF1FC0(Object_140BF1FC0*p,unsigned flags){p->~Object_140BF1FC0();if(flags&1)Delete_140BF1FC0(p);return p;}
