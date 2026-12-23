// Empties the small-buffer array: zeroes the size and, when the storage is on the heap, frees it through the
// installed free hook (or the default free) and switches back to the inline buffer.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Array_00000001407FD010
{
    unsigned int nBits;   // bits 0-30: size, bit 31: storage is on the heap
    union
    {
        struct
        {
            void* pHeap;               // 0x08
            int nHeapCapacity;         // 0x10
        };
        long long aInline[1];          // 0x08
    };

    bool IsHeap() const
    {
        return static_cast<unsigned char>(nBits >> 31) != 0;
    }

    void* Data()
    {
        if (static_cast<int>(nBits) < 0)
            return pHeap;
        return reinterpret_cast<void*>((reinterpret_cast<unsigned long long>(this) + 0xF) & ~7ull);
    }
};

struct SmallArray_00000001407ECC80;

// 0x00000001407ECC80
void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArrayArg)
{
    Array_00000001407FD010* pArray = (Array_00000001407FD010*)pArrayArg;
    pArray->nBits &= 0x80000000;
    if (pArray->IsHeap())
    {
        void* pData = pArray->Data();
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
        pArray->nBits &= 0x7FFFFFFF;
    }
    if (pArray->IsHeap())
        pArray->nHeapCapacity = 0;
}
