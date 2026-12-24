struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_00000001404C99A0 { char unk0x00[0x20]; };
struct Element_1404C9A20 { char unk0x00[0x40]; };
void sub_00000001404C99A0(Entry_00000001404C99A0* pFirst, Entry_00000001404C99A0* pLast);   // 0x00000001404C99A0
void sub_00000001404C9A20(Element_1404C9A20* pFirst, Element_1404C9A20* pLast);   // 0x00000001404C9A20

// A blz-style vector: destroys its elements, then frees the buffer when it owns it (capacity's top bit clear).
template <class T, void (*Destroy)(T*, T*)>
struct Vector_1404BBA90
{
    T* pData;               // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
    long long nUnused;      // 0x18

    ~Vector_1404BBA90()
    {
        Destroy(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
            pData = nullptr;
        }
    }
};

struct Owner_1404BBA90
{
    Vector_1404BBA90<Element_1404C9A20, sub_00000001404C9A20> tElements;   // 0x00
    Vector_1404BBA90<Entry_00000001404C99A0, sub_00000001404C99A0> tEntries;  // 0x20
};

// Destroys both vectors of the owner, the later member first.
// 0x00000001404BBA90
void sub_00000001404BBA90(Owner_1404BBA90* pOwner)
{
    pOwner->~Owner_1404BBA90();
}
