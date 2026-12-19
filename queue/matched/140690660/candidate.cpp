struct OptionalShared_14018B020;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140690660
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};
struct Member_140690660;
void sub_000000014018B020(OptionalShared_14018B020* pOptional);   // 0x000000014018B020

struct Element_140690660
{
    Buffer_140690660 tFirst;            // 0x00
    char unk0x18[0x30 - 0x18];
    Buffer_140690660 tSecond;           // 0x30
    char unk0x48[0x58 - 0x48];
    char aMember[0x70 - 0x58];          // 0x58
};

inline void FreeBuffer(Buffer_140690660* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

// Destroys every element in the range: its member at +0x58, then its two owned buffers.
// 0x0000000140690660
void sub_0000000140690660(Element_140690660* pFirst, Element_140690660* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_000000014018B020(reinterpret_cast<OptionalShared_14018B020*>((Member_140690660*)pFirst->aMember));
        FreeBuffer(&pFirst->tSecond);
        FreeBuffer(&pFirst->tFirst);
    }
}
