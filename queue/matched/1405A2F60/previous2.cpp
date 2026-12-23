struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_14057DF90 { 
    ~Element_14057DF90();   // 0x000000014057DF90
char _unk0x00[0xD0]; };

struct Vector_1405A2F60
{
    Element_14057DF90* pBegin;              // 0x00
    Element_14057DF90* pEnd;                // 0x08
    Element_14057DF90* pCapacity;           // 0x10
};

inline void DestroyRange_1405A2F60(Element_14057DF90* pFirst, Element_14057DF90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_14057DF90();
}
inline void Deallocate_1405A2F60(Element_14057DF90* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001405A2F60
void sub_00000001405A2F60(Vector_1405A2F60* pVector, Element_14057DF90* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_14057DF90*& rFirst = pVector->pBegin;
    Element_14057DF90*& rLast = pVector->pEnd;
    Element_14057DF90*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405A2F60(rFirst, rLast);
        Deallocate_1405A2F60(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

