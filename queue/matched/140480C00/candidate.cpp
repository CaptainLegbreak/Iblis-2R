// rapidjson GenericDocument::Int64: pushes a new value holding the signed 64-bit number onto the parse stack.

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Data_140480C00
{
    struct
    {
        long long i64;                          // 0x00
    } n;
    struct
    {
        char aPayload[14];
        unsigned short flags;                   // 0x0E
    } f;
};

struct GenericValue_140480C00
{
    Data_140480C00 data_;

    GenericValue_140480C00(long long i64) : data_()
    {
        data_.n.i64 = i64;
        data_.f.flags = 0x96;
        if (i64 >= 0)
        {
            data_.f.flags |= 0x100;
            if (!(static_cast<unsigned long long>(i64) & 0xFFFFFFFF00000000ULL))
                data_.f.flags |= 0x40;
            if (!(static_cast<unsigned long long>(i64) & 0xFFFFFFFF80000000ULL))
                data_.f.flags |= 0x20;
        }
        else if (i64 >= static_cast<long long>(0xFFFFFFFF80000000ULL))
            data_.f.flags |= 0x20;
    }
};

struct Stack_140480CB0
{
    void* pAllocator;                           // 0x00
    void* pOwnAllocator;                        // 0x08
    char* pStack;                               // 0x10
    char* pStackTop;                            // 0x18
    char* pStackEnd;                            // 0x20
};

void sub_00000001404810C0(Stack_140480CB0* pStack);   // 0x00000001404810C0

struct Document_140480C00
{
    char aUnk00[0x20];
    Stack_140480CB0 tStack;                     // 0x20
};

// 0x0000000140480C00
bool sub_0000000140480C00(Document_140480C00* pDocument, long long i64)
{
    Stack_140480CB0* pStack = &pDocument->tStack;
    if ((long long)sizeof(GenericValue_140480C00) > pStack->pStackEnd - pStack->pStackTop)
        sub_00000001404810C0(pStack);
    void* pTop = pStack->pStackTop;
    pStack->pStackTop += sizeof(GenericValue_140480C00);
    new (pTop) GenericValue_140480C00(i64);
    return true;
}
