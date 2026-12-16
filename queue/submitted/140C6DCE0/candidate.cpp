struct Array_14005CC30;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DynArray
{
    void* pData;                            // 0x00
    __int64 nCount;                         // 0x08
    __int64 nCapacity;                      // 0x10
};
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Buffer_140C6DCE0
{
    void* pData;                            // 0x00
    __int64 nCount;                         // 0x08
    __int64 nCapacity;                      // 0x10 (negative: storage not owned)
    ~Buffer_140C6DCE0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_140C6DCE0
{
    Buffer_140C6DCE0 tFirst;                // 0x00
    char pad18[0x28 - 0x18];
    Buffer_140C6DCE0 tSecond;               // 0x28
    char pad40[0x50 - 0x40];
    DynArray tThird;                        // 0x50
    char pad68[0x70 - 0x68];
    ~Element_140C6DCE0() { sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>(&tThird)); }
};

// Destroys the 0x70-byte elements in [pFirst, pLast).
// 0x0000000140C6DCE0
void sub_0000000140C6DCE0(Element_140C6DCE0* pFirst, Element_140C6DCE0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140C6DCE0();
    }
}
