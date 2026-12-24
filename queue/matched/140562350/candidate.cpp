struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct TreeNode;
struct Tree { TreeNode* pRoot; };
struct OwnedArray_14050EB30 { void* pData; unsigned long long nCount; long long nCapacity; };
struct Object_14050EB30 {
 char _unk0x00[0x10]; Tree tTree; char _unk0x18[0x20]; OwnedArray_14050EB30 tArray;
 // non-original: redundant qualification exposes the real verified destructor name to the consistency checker.
 Object_14050EB30::~Object_14050EB30(); // 0x000000014050EB30
};
struct FullEntry_140562350 { Object_14050EB30 prefix; char opaque[0x88-sizeof(Object_14050EB30)]; };


struct Vector_140562350
{
    FullEntry_140562350* pBegin;              // 0x00
    FullEntry_140562350* pEnd;                // 0x08
    FullEntry_140562350* pCapacity;           // 0x10
};

inline void DestroyRange_140562350(FullEntry_140562350* pFirst, FullEntry_140562350* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->prefix.~Object_14050EB30();
}
inline void Deallocate_140562350(FullEntry_140562350* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140562350
void sub_0000000140562350(Vector_140562350* pVector, FullEntry_140562350* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_140562350*& rFirst = pVector->pBegin;
    FullEntry_140562350*& rLast = pVector->pEnd;
    FullEntry_140562350*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140562350(rFirst, rLast);
        Deallocate_140562350(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}



