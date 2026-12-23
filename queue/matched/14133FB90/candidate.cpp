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


struct Object_14151BF90;
struct D2Message14151BDD0Strc;
void* sub_000000014151BDD0(D2Message14151BDD0Strc* pObject);   // 0x000000014151BDD0
struct Array_140A692E0;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};
struct Field_14133FB90{Object_14151BF90** ppElements;int nSize,nAllocated,nCapacity;};
// 0x000000014133FB90
Object_14151BF90* sub_000000014133FB90(Field_14133FB90* p){if(p->nSize<p->nAllocated)return p->ppElements[p->nSize++];if(p->nAllocated==p->nCapacity)(reinterpret_cast<Array_140A692E0*>(p))->Reserve(p->nCapacity+1);void* memory=GetAllocator()->Alloc(72,16);auto value=memory?((Object_14151BF90*)sub_000000014151BDD0((D2Message14151BDD0Strc*)memory)):nullptr;++p->nAllocated;p->ppElements[p->nSize++]=value;return value;}
