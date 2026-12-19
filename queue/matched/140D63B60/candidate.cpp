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

extern const char g_0000000141732A70[]; // 0x0000000141732A70
struct D2Object140D60240Strc;
void sub_0000000140D60240(D2Object140D60240Strc*); // 0x0000000140D60240
struct Control_140D63B60{const void*vtbl;int uses,weaks;void*p;void(*deleter)(D2Object140D60240Strc*);Control_140D63B60(void*v):vtbl(g_0000000141732A70),uses(1),weaks(1),p(v),deleter(sub_0000000140D60240){}};
struct Shared_140D63B60{void*p;Control_140D63B60*c;};
inline void* operator new(unsigned long long,void*p) noexcept{return p;}
// 0x0000000140D63B60
Shared_140D63B60* sub_0000000140D63B60(Shared_140D63B60*self,void*p){self->p=p;auto memory=GetAllocator()->Allocate(sizeof(Control_140D63B60),16);self->c=memory?new(memory)Control_140D63B60(p):nullptr;return self;}
