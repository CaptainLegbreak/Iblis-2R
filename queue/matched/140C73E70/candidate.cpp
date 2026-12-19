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


struct D2Message14140D830Strc;
void* sub_00000001413EA580(D2Message14140D830Strc*); // 0x00000001413EA580
struct RepeatedPtrField_14015C740;
void sub_0000000140A692E0(RepeatedPtrField_14015C740*,int); // 0x0000000140A692E0
struct Field_140C73E70{D2Message14140D830Strc** ppElements;int nSize,nAllocated,nCapacity;};
// 0x0000000140C73E70
D2Message14140D830Strc* sub_0000000140C73E70(Field_140C73E70* p){if(p->nSize<p->nAllocated)return p->ppElements[p->nSize++];if(p->nAllocated==p->nCapacity)sub_0000000140A692E0(reinterpret_cast<RepeatedPtrField_14015C740*>(p),p->nCapacity+1);void* memory=GetAllocator()->Alloc(72,16);auto value=memory?static_cast<D2Message14140D830Strc*>(sub_00000001413EA580(static_cast<D2Message14140D830Strc*>(memory))):nullptr;++p->nAllocated;p->ppElements[p->nSize++]=value;return value;}
