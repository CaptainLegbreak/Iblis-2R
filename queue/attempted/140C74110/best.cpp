struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

#include <new>
extern const char g_00000001417320E0[]; // 0x00000001417320E0
struct Node_140C74110{const void* pVtbl;int nType;unsigned long long n10,n18,n20;int n28;unsigned long long n30;Node_140C74110():pVtbl(g_00000001417320E0),nType(6),n10(0),n18(0),n20(0),n28(0),n30(0){} };
struct Owned_140C74110{virtual void Destroy(unsigned int);};
struct Object_140C74110{char unk0[0x40];Owned_140C74110* p40;bool b48;char unk49[0x60-0x49];bool b60;};
// 0x0000000140C74110
void sub_0000000140C74110(Object_140C74110* pThis){pThis->b60=false;pThis->b48=true;void* pMemory=GetAllocator()->Alloc(56,16);Node_140C74110* pNew=pMemory?new(pMemory)Node_140C74110:nullptr;Owned_140C74110* pOld=pThis->p40;pThis->p40=(Owned_140C74110*)pNew;if(pOld)pOld->Destroy(1);}
