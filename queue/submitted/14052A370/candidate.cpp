struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_0000000140538240 { char unk0x00[0x20]; };
struct Element_1405382C0 { char unk0x00[0x40]; };
void sub_0000000140538240(Entry_0000000140538240* pFirst, Entry_0000000140538240* pLast);   // 0x0000000140538240
void sub_00000001405382C0(Element_1405382C0* pFirst, Element_1405382C0* pLast);   // 0x00000001405382C0

// A blz-style vector: destroys its elements, then frees the buffer when it owns it (capacity's top bit clear).
template <class T, void (*Destroy)(T*, T*)>
struct Vector_14052A370
{
    T* pData;               // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
    long long nUnused;      // 0x18

    ~Vector_14052A370()
    {
        Destroy(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
            pData = nullptr;
        }
    }
};

struct Owner_14052A370
{
    Vector_14052A370<Element_1405382C0, sub_00000001405382C0> tElements;   // 0x00
    Vector_14052A370<Entry_0000000140538240, sub_0000000140538240> tEntries;  // 0x20
};

// Destroys both vectors of the owner, the later member first.
// 0x000000014052A370
void sub_000000014052A370(Owner_14052A370* pOwner)
{
    pOwner->~Owner_14052A370();
}
