// Appends a default-constructed 128-byte entry (two empty inline strings and zeroed fields) to the array.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct String_140C20C10
{
    char* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity;    // 0x10, top bit set: inline storage
    char aInline[0x10];              // 0x18

    String_140C20C10() : pData(aInline), nSize(0), nCapacity(0x800000000000000Full) { aInline[0] = 0; }
};

struct Entry_140C20C10
{
    String_140C20C10 tFirst;         // 0x00
    String_140C20C10 tSecond;        // 0x28
    unsigned char aRest[0x30];       // 0x50
};

struct Array_140C20C10
{
    Entry_140C20C10* pData;          // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity;    // 0x10, top bit: storage not owned
};
void sub_0000000140C20380(Array_140C20C10* pArray, unsigned long long nCapacity);   // 0x0000000140C20380

// 0x0000000140C20C10
void sub_0000000140C20C10(Array_140C20C10* pArray)
{
    unsigned long long nCapacity = pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (nCapacity == pArray->nSize)
        sub_0000000140C20380(pArray, pArray->nSize + 1);
    new (&pArray->pData[pArray->nSize]) Entry_140C20C10();
    ++pArray->nSize;
}
