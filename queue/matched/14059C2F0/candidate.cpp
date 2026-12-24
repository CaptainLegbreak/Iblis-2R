struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct alignas(8) FullEntry_14059C2F0 { char data[0x6B0]; };
struct Array_14047DF50;
void sub_0000000140534030(Array_14047DF50* pObject);   // 0x0000000140534030

struct Vector_14059C2F0
{
    FullEntry_14059C2F0* pBegin;              // 0x00
    FullEntry_14059C2F0* pEnd;                // 0x08
    FullEntry_14059C2F0* pCapacity;           // 0x10
};

inline void DestroyRange_14059C2F0(FullEntry_14059C2F0* pFirst, FullEntry_14059C2F0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140534030((Array_14047DF50*)pFirst);
}
inline void Deallocate_14059C2F0(FullEntry_14059C2F0* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x000000014059C2F0
void sub_000000014059C2F0(Vector_14059C2F0* pVector, FullEntry_14059C2F0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_14059C2F0*& rFirst = pVector->pBegin;
    FullEntry_14059C2F0*& rLast = pVector->pEnd;
    FullEntry_14059C2F0*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_14059C2F0(rFirst, rLast);
        Deallocate_14059C2F0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}

