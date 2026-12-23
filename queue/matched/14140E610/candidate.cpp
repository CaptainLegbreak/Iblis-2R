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


struct Message_1414078A0;
void* sub_00000001414078A0(Message_1414078A0* pObject);   // 0x00000001414078A0
struct Array_140A692E0;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Field_14140E610{void** ppElements;int nSize,nAllocated,nCapacity;};
// 0x000000014140E610
void* sub_000000014140E610(Field_14140E610* p){if(p->nSize<p->nAllocated)return p->ppElements[p->nSize++];if(p->nAllocated==p->nCapacity)(reinterpret_cast<Array_140A692E0*>(p))->Reserve(p->nCapacity+1);void* memory=GetAllocator()->Alloc(136,16);auto value=memory?sub_00000001414078A0((Message_1414078A0*)(static_cast<void*>(memory))):nullptr;++p->nAllocated;p->ppElements[p->nSize++]=value;return value;}
