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

struct GlobalAllocator_1405A2E40{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern void** g_0000000141D0CEA0; // 0x0000000141D0CEA0
struct Object_1408D77E0;
void sub_00000001408D77E0(Object_1408D77E0*); // 0x00000001408D77E0
struct Element_1408D59A0{char data[0x68];};struct Array_1408D59A0{Element_1408D59A0*p;unsigned long long n;long long cap;};
// 0x00000001408D59A0
Array_1408D59A0* sub_00000001408D59A0(Array_1408D59A0*a){auto end=a->p+a->n;for(auto p=a->p;p!=end;++p)sub_00000001408D77E0(reinterpret_cast<Object_1408D77E0*>(p));if(a->cap>=0){if(a->p)reinterpret_cast<GlobalAllocator_1405A2E40*>(&g_0000000141D0CEA0)->Free(a->p);a->p=nullptr;}GetAllocator()->Free(a);return a;}
