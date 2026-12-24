// Frees the storage of nine arrays of one object, last member first (an inlined destructor); the array at 0x460
// destroys its elements first.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An array whose memory comes from the default allocator; a negative capacity means the memory is not owned.
struct Element_140685E70
{
    void* pData;                // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10
};

void sub_00000001406863A0(Element_140685E70* pArray);   // 0x00000001406863A0

struct Object_14086E1E0
{
    Element_140685E70 tArray0000;       // 0x0000
    char aBuffer0018[0x98 - 0x18];
    Element_140685E70 tArray0098;       // 0x0098
    char aBuffer00B0[0x150 - 0xB0];
    Element_140685E70 tArray0150;       // 0x0150
    char aBuffer0168[0x208 - 0x168];
    Element_140685E70 tArray0208;       // 0x0208
    char aBuffer0220[0x2C0 - 0x220];
    Element_140685E70 tArray02C0;       // 0x02C0
    char aBuffer02D8[0x378 - 0x2D8];
    Element_140685E70 tArray0378;       // 0x0378
    char aBuffer0390[0x460 - 0x390];
    Element_140685E70 tArray0460;       // 0x0460
    char aBuffer0478[0x17F8 - 0x478];
    Element_140685E70 tArray17F8;       // 0x17F8
    char aBuffer1810[0x1828 - 0x1810];
    Element_140685E70 tArray1828;       // 0x1828
};

// The array's storage release, inlined.
inline void Array_Free_14086E1E0(Element_140685E70* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

// 0x000000014086E1E0
void sub_000000014086E1E0(Object_14086E1E0* pObject)
{
    Array_Free_14086E1E0(&pObject->tArray1828);
    Array_Free_14086E1E0(&pObject->tArray17F8);
    sub_00000001406863A0(&pObject->tArray0460);
    Array_Free_14086E1E0(&pObject->tArray0378);
    Array_Free_14086E1E0(&pObject->tArray02C0);
    Array_Free_14086E1E0(&pObject->tArray0208);
    Array_Free_14086E1E0(&pObject->tArray0150);
    Array_Free_14086E1E0(&pObject->tArray0098);
    Array_Free_14086E1E0(&pObject->tArray0000);
}
