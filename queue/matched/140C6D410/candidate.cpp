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
struct Element_140C6DCE0;
void sub_0000000140C6DCE0(Element_140C6DCE0*,Element_140C6DCE0*); // 0x140C6DCE0
extern const char g_00000001417320E0[]; // 0x1417320E0
struct Object_140C6D410{const void*vtbl;char pad[40];Element_140C6DCE0*data;long long count,capacity;~Object_140C6D410(){sub_0000000140C6DCE0(data,(Element_140C6DCE0*)((char*)data+count*112));if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);data=nullptr;}vtbl=g_00000001417320E0;}};
// non-original: inferred object destructor and named engine delete adapter.
inline void Delete_140C6D410(void*p){auto a=GetAllocator();if(p)a->Free(p);}
// 0x140C6D410
Object_140C6D410*sub_0000000140C6D410(Object_140C6D410*p,unsigned flags){p->~Object_140C6D410();if(flags&1)Delete_140C6D410(p);return p;}
