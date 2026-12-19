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

void sub_00000001407E3030(void**); // 0x1407E3030
using FreeHook_140FBDE90=void(*)(void*,int);
extern FreeHook_140FBDE90 g_0000000141DE7278; // 0x141DE7278
extern const char g_00000001417B9230[]; // 0x1417B9230
extern const char g_00000001417B9208[]; // 0x1417B9208
// Non-original Win64 ABI adaptation: defaultfree consumes only pointerRCX; observed zeroRDX is passed explicitly without altering its canonical declaration.
inline void Release_140FBDE90(void*p,int size){auto release=g_0000000141DE7278;if(release)release(p,size);else reinterpret_cast<FreeHook_140FBDE90>(sub_00000001407E3030)(p,size);}
struct Held_140FBDE90{virtual void Destroy(int);};
struct Object_140FBDE90{const void*vtbl;void*pad;Held_140FBDE90*held;~Object_140FBDE90(){vtbl=g_00000001417B9230;auto p=held;if(p){p->Destroy(0);Release_140FBDE90(p,0);}vtbl=g_00000001417B9208;}};
// non-original: inferred deleting-dtor and named engine delete adapter.
inline void Delete_140FBDE90(void*p){auto a=GetAllocator();if(p)a->Free(p);}
// 0x140FBDE90
Object_140FBDE90*sub_0000000140FBDE90(Object_140FBDE90*p,unsigned flags){p->~Object_140FBDE90();if(flags&1)Delete_140FBDE90(p);return p;}




