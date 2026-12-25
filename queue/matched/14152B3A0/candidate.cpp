struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14152B3A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x18];                     // 0x18

    __forceinline ~String_14152B3A0()
    {
        if (nCapacity >= 0)
        {
            char* const pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};
struct Pair_14152B3A0
{
    String_14152B3A0 tFirst;                // 0x00
    String_14152B3A0 tSecond;               // 0x30
};
extern Pair_14152B3A0 g_0000000141C1A588;   // 0x0000000141C1A588

// The destructor of a static pair of strings.
// 0x000000014152B3A0
void sub_000000014152B3A0()
{
    g_0000000141C1A588.~Pair_14152B3A0();
}
