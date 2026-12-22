// iblis: eh:sc
template<class T, class I> __forceinline T& At1(T* p, I i) { return p[i]; }
template<class T, class I> __forceinline T& At2(I i, T* p) { return p[i]; }
template<class T, class I> __forceinline T& At3(T* const& p, const I& i) { return p[i]; }
template<class T, class I> __forceinline T& At4(T* p, I i) { return *(T*)((unsigned long long)p + i * sizeof(T)); }
template<class T, class I> __forceinline T& At5(T* p, I i) { return *(T*)(i * sizeof(T) + (unsigned long long)p); }
template<class T, class I> __forceinline T& At6(T* p, I i) { T* q = p; q += i; return *q; }
template<class T, class I> __forceinline T& At7(T* p, I i) { const unsigned long long n = i * sizeof(T); return *(T*)((char*)p + n); }
template<class T, class I> __forceinline T& At8(T* p, I i) { const long long n = (long long)i; T* const q = p; return *(n + q); }
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& At9(T* p, I i) { AtS<T> s = { p }; return s[i]; }
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
template<class T, class I> __forceinline T& AtB(T* p, I i) { long long n = (long long)i; long long& r = n; return p[r]; }
template<class T, class I> __forceinline T& AtC(T* p, I i) { T* q = p; T*& r = q; return r[i]; }
template<class T, class I> __forceinline T& AtD(T* p, I i) { const T* q = p + i; return *(T*)q; }
template<class T, class I> __forceinline T& AtE(T* p, I i) { return *(T*)((char*)p - (-(long long)i * (long long)sizeof(T))); }
template<class T, class I> __forceinline T& AtF(T* p, I i) { union { T* q; unsigned long long n; } u; u.q = p; u.n += i * sizeof(T); return *u.q; }
template<class T, class I> __forceinline T& AtG(T* const& p, const I& i) { T* q = p; I n = i; return q[n]; }
template<class T, class I> __forceinline T& AtH(T* const& p, const I& i) { I n = i; T* q = p; return q[n]; }
template<class T, class I> struct AtP { T* b; I n; };
template<class T, class I> struct AtQ { I n; T* b; };
template<class T, class I> __forceinline T& AtI(T* p, I i) { AtP<T, I> s; s.b = p; s.n = i; const AtP<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtJ(T* p, I i) { AtQ<T, I> s; s.n = i; s.b = p; const AtQ<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
template<class T, class I> __forceinline T& AtL(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return *r.b; }
template<class T, class I> __forceinline T& AtM(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; const long long n = (long long)i; const long long& k = n; return r.b[k]; }
template<class T, class I> __forceinline T& AtN(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }
template<class T, class I> __forceinline T& AtO(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>* r = &s; return *(T*)((unsigned long long)i * sizeof(T) + (unsigned long long)r->b); }
template<class T, class I> __forceinline T& AtR(T* p, I i) { AtS<T> s; s.b = p; T*& r = s.b; return r[i]; }
struct Resource_140A2F2A0
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
};
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

struct Buffer_140A2F590
{
    int nId;                                    // 0x00
    void* pResource;                            // 0x08
    unsigned long long nAddress;                // 0x10
    char pad18[0x60 - 0x18];
    Resource_140A2F2A0* pManaged;               // 0x60
};
struct ConstantBuffer_140A2F590
{
    Buffer_140A2F590* pBuffer;                  // 0x00
    unsigned int nOffset;                       // 0x08
    unsigned int nSize;                         // 0x0C
    char pad10[8];
};
struct ConstantBufferView_140A2F590
{
    unsigned long long nLocation;               // 0x00
    unsigned int nSize;                         // 0x08
};
struct ID3D12Device_140A2F590
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void CreateConstantBufferView(const ConstantBufferView_140A2F590* pDesc, unsigned long long nHandle);   // 0x88
};
struct Device_140A2F590
{
    char pad00[0x68];
    ID3D12Device_140A2F590* pDevice;            // 0x68
};
struct Item_140A2F590
{
    unsigned char nKind;                        // 0x00
    char pad01[3];
    unsigned int nFirst;                        // 0x04
    unsigned int nSlot;                         // 0x08
    unsigned int nCount;                        // 0x0C
};
struct Group_140A2F590
{
    Item_140A2F590* pItems;                     // 0x00
    unsigned int nItems;                        // 0x08
    unsigned int n0C;                           // 0x0C
    unsigned int nFirstSlot;                    // 0x10
};
struct DescriptorHeap_140A2F590
{
    char pad00[0xF8];
    unsigned int nIncrement;                    // 0xF8
};
struct Pool_140A2F590
{
    char pad00[0x18];
    DescriptorHeap_140A2F590* pHeap;            // 0x18
};
struct CmdList_140A2F590
{
    char pad00[0x28];
    Device_140A2F590* pDevice;                  // 0x28
    char pad30[0x58 - 0x30];
    void* pTracker;                             // 0x58
    char pad60[0xE0 - 0x60];
    unsigned long long nDirty;                  // 0xE0
    char padE8[0x100 - 0xE8];
    Pool_140A2F590* pPool;                      // 0x100
    Group_140A2F590* pGroups;                   // 0x108
    unsigned int nGroups;                       // 0x110
    unsigned long long* pSlots;                 // 0x118
    char pad120[0x130 - 0x120];
    unsigned long long nHandles;                // 0x130

    void Track(Buffer_140A2F590* pBuffer)
    {
        Resource_140A2F2A0* pManaged = pBuffer->pManaged;
        if (pManaged) if (pManaged->pUnderlying)
            sub_0000000140A1EA30(pTracker, pManaged);
    }
    void SetConstantBuffers(unsigned int nGroup, unsigned int nItem, unsigned int nFirst, unsigned int nCount, const ConstantBuffer_140A2F590* pBuffers);
};

// Writes views of constant buffers into the descriptors of one item of a group, marks the group dirty and keeps the
// buffers resident.
// 0x0000000140A2F590
void CmdList_140A2F590::SetConstantBuffers(unsigned int nGroup, unsigned int nItem, unsigned int nFirst, unsigned int nCount, const ConstantBuffer_140A2F590* pBuffers)
{ const ConstantBuffer_140A2F590*& l_pBuffers = pBuffers;
    struct W_pD3D_1 { ID3D12Device_140A2F590* v; }; W_pD3D_1 w_pD3D; w_pD3D.v = pDevice->pDevice; ID3D12Device_140A2F590*& pD3D = w_pD3D.v;
    const Group_140A2F590& tGroup = pGroups[nGroup];
    const Item_140A2F590& tItem = tGroup.pItems[nItem];
    unsigned int const& nKind = tItem.nKind;
    if (nKind < 7)
    {
        const unsigned int nIncrement = pPool->pHeap->nIncrement;
        unsigned long long nHandle = nHandles + (nKind * 14 + tItem.nFirst + nFirst) * nIncrement;
        unsigned long long* pSlot = &pSlots[tItem.nSlot + tGroup.nFirstSlot + nFirst];
        for (unsigned int i = 0; i < nCount; ++i)
        {
            ConstantBufferView_140A2F590 tView;
            tView.nSize = AtA(l_pBuffers, i).nSize;
            nHandle += nIncrement;
            tView.nLocation = l_pBuffers[i].pBuffer->nAddress + l_pBuffers[i].nOffset;
            pD3D->CreateConstantBufferView(&tView, nHandle);
            pSlot[i] = nHandle;
        }
        nDirty |= 1ull << nGroup;
    }
    for (unsigned int i = 0; i < nCount; ++i)
        Track(l_pBuffers[i].pBuffer);
}
