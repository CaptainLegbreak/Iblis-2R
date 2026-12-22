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
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}


struct Msg_141267130;
Msg_141267130* sub_0000000141267130(Msg_141267130*); // 0x0000000141267130
struct RepeatedPtrField_14015C740;
void Reserve(RepeatedPtrField_14015C740*,int); // 0x0000000140A692E0
struct Field_141269640{Msg_141267130** ppElements;int nSize,nAllocated,nCapacity;};
// 0x0000000141269640
Msg_141267130* sub_0000000141269640(Field_141269640* p){if(p->nSize<p->nAllocated)return p->ppElements[p->nSize++];if(p->nAllocated==p->nCapacity)Reserve(reinterpret_cast<RepeatedPtrField_14015C740*>(p),p->nCapacity+1);void* memory=GetAllocator()->Alloc(96,16);auto value=memory?sub_0000000141267130(static_cast<Msg_141267130*>(memory)):nullptr;++p->nAllocated;p->ppElements[p->nSize++]=value;return value;}
