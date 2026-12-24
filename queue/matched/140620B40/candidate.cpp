struct OptionalShared_1401568C0;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140620B40
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};
struct Member_140620B40;
void sub_00000001401568C0(OptionalShared_1401568C0* pOptional);   // 0x00000001401568C0

struct Element_140620B40
{
    Buffer_140620B40 tFirst;            // 0x00
    char unk0x18[0x30 - 0x18];
    Buffer_140620B40 tSecond;           // 0x30
    char unk0x48[0x58 - 0x48];
    char aMember[0x70 - 0x58];          // 0x58
};

inline void FreeBuffer(Buffer_140620B40* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

// Destroys every element in the range: its member at +0x58, then its two owned buffers.
// 0x0000000140620B40
void sub_0000000140620B40(Element_140620B40* pFirst, Element_140620B40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_00000001401568C0(reinterpret_cast<OptionalShared_1401568C0*>((Member_140620B40*)pFirst->aMember));
        FreeBuffer(&pFirst->tSecond);
        FreeBuffer(&pFirst->tFirst);
    }
}
