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
struct Buffer_14107D600{void*data;unsigned long long count;long long capacity;~Buffer_14107D600(){if(capacity>=0){auto memory=data;sub_0000000140B3AC60()->Free(memory);data=0;}}};
struct String_14107D600{void*data;unsigned long long count;long long capacity;char buffer[16];~String_14107D600(){if(capacity>=0){auto memory=data;sub_0000000140B3AC60()->Free(memory);}}};
inline void Delete_14107D600(void*p){auto a=GetAllocator();if(p)a->Free(p);}
struct Object_14107D600{void*vtbl;String_14107D600 text;Buffer_14107D600*inner;~Object_14107D600(){auto p=inner;if(p){p->~Buffer_14107D600();Delete_14107D600(p);}}};
// non-original: inferred string/owned-buffer member destructor layout.
// 0x14107D600
Object_14107D600*sub_000000014107D600(Object_14107D600*p){p->~Object_14107D600();return p;}
