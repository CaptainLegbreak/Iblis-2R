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

void sub_0000000140771F10(void**); // 0x140771F10
using Free_00000001405A5060=void(*)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x141CF8068
extern const char g_00000001416C2C28[]; // 0x1416C2C28
extern const char g_00000001416CBC30[]; // 0x1416CBC30
// Non-original Win64 ABI adaptation: defaultfree consumes only pointerRCX; native also passes zeroRDX, kept explicitly without changing its canonical declaration.
inline void Release_140ECC300(void*p,int size){auto release=g_0000000141CF8068;if(release)release(p,size);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p,size);}
struct Held_140ECC300{virtual void Destroy(int);};
struct Object_140ECC300{const void*vtbl;void*pad;Held_140ECC300*held;~Object_140ECC300(){vtbl=g_00000001416C2C28;auto p=held;if(p){p->Destroy(0);Release_140ECC300(p,0);}vtbl=g_00000001416CBC30;}};
// non-original: inferred deleting-dtor and named engine delete adapter.
inline void Delete_140ECC300(void*p){auto a=GetAllocator();if(p)a->Free(p);}
// 0x140ECC300
Object_140ECC300*sub_0000000140ECC300(Object_140ECC300*p,unsigned flags){p->~Object_140ECC300();if(flags&1)Delete_140ECC300(p);return p;}




