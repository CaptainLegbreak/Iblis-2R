// Ported by tools/clone_port.py from the verified 0x0000000140C6C550 (sub_0000000140C6C550): the same code once relocations are masked.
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

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140C6C550{void*p;unsigned long long n;long long cap;char data[16];~String_140C6C550(){if(cap>=0){auto v=p;sub_0000000140BB4BD0()->Free(v);}}};
struct Object_140C6C550{char pad[16];String_140C6C550 first;String_140C6C550 second;~Object_140C6C550(){};};
// non-original: named form of the engine delete helper to keep the source parser unambiguous.
inline void Delete_140C6C550(void*p) noexcept{auto a=GetAllocator();if(p)a->Free(p);}
// 0x00000001413A4110
Object_140C6C550* sub_00000001413A4110(Object_140C6C550*p,unsigned flags){p->~Object_140C6C550();if(flags&1)Delete_140C6C550(p);return p;}
