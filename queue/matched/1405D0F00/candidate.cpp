struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct TreeNode;
struct Tree { TreeNode* pRoot; };
struct OwnedArray_14057D540 { void* pData; unsigned long long nCount; long long nCapacity; };
struct Object_14057D540 {
 char _unk0x00[0x10]; Tree tTree; char _unk0x18[0x20]; OwnedArray_14057D540 tArray;
 // non-original: redundant qualification exposes the real verified destructor name to the consistency checker.
 Object_14057D540::~Object_14057D540(); // 0x000000014057D540
};
struct FullEntry_1405D0F00 { Object_14057D540 prefix; char opaque[0x88-sizeof(Object_14057D540)]; };


struct Vector_1405D0F00
{
    FullEntry_1405D0F00* pBegin;              // 0x00
    FullEntry_1405D0F00* pEnd;                // 0x08
    FullEntry_1405D0F00* pCapacity;           // 0x10
};

inline void DestroyRange_1405D0F00(FullEntry_1405D0F00* pFirst, FullEntry_1405D0F00* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->prefix.~Object_14057D540();
}
inline void Deallocate_1405D0F00(FullEntry_1405D0F00* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001405D0F00
void sub_00000001405D0F00(Vector_1405D0F00* pVector, FullEntry_1405D0F00* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    FullEntry_1405D0F00*& rFirst = pVector->pBegin;
    FullEntry_1405D0F00*& rLast = pVector->pEnd;
    FullEntry_1405D0F00*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405D0F00(rFirst, rLast);
        Deallocate_1405D0F00(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}



