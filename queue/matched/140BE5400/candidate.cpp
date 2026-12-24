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
struct String_140BE5400{void*p;unsigned long long n;long long cap;char data[16];~String_140BE5400(){if(cap>=0){auto v=p;sub_0000000140B3AC60()->Free(v);}}};
struct Object_140BE5400{char pad[16];String_140BE5400 first;char pad38[8];String_140BE5400 second;~Object_140BE5400(){};};
// non-original: named form of the engine delete helper to keep the source parser unambiguous.
inline void Delete_140BE5400(void*p) noexcept{auto a=GetAllocator();if(p)a->Free(p);}
// 0x0000000140BE5400
Object_140BE5400* sub_0000000140BE5400(Object_140BE5400*p,unsigned flags){p->~Object_140BE5400();if(flags&1)Delete_140BE5400(p);return p;}
