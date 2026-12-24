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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}


struct D2Message14140D830Strc;
void* sub_000000014135BD00(D2Message14140D830Strc*); // 0x000000014135BD00
struct Array_1409EF5D0;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};
struct Field_140BF88E0{D2Message14140D830Strc** ppElements;int nSize,nAllocated,nCapacity;};
// 0x0000000140BF88E0
D2Message14140D830Strc* sub_0000000140BF88E0(Field_140BF88E0* p){if(p->nSize<p->nAllocated)return p->ppElements[p->nSize++];if(p->nAllocated==p->nCapacity)(reinterpret_cast<Array_1409EF5D0*>(p))->Reserve(p->nCapacity+1);void* memory=GetAllocator()->Alloc(72,16);auto value=memory?static_cast<D2Message14140D830Strc*>(sub_000000014135BD00(static_cast<D2Message14140D830Strc*>(memory))):nullptr;++p->nAllocated;p->ppElements[p->nSize++]=value;return value;}
