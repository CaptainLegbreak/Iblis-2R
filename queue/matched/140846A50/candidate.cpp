struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140548770;
struct Array_140533C80 { Element_140548770* pData; long long nCount,nCapacity; };
struct Pair_140533C80 { Array_140533C80 tFirst,tSecond; };
void sub_0000000140533C80(Pair_140533C80* pElement);   // 0x0000000140533C80

struct Vector_140846A50
{
    Pair_140533C80* pBegin;              // 0x00
    Pair_140533C80* pEnd;                // 0x08
    Pair_140533C80* pCapacity;           // 0x10
};

inline void DestroyRange_140846A50(Pair_140533C80* pFirst, Pair_140533C80* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140533C80(pFirst);
}
inline void Deallocate_140846A50(Pair_140533C80* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140846A50
void sub_0000000140846A50(Vector_140846A50* pVector, Pair_140533C80* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Pair_140533C80*& rFirst = pVector->pBegin;
    Pair_140533C80*& rLast = pVector->pEnd;
    Pair_140533C80*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140846A50(rFirst, rLast);
        Deallocate_140846A50(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


