// rapidjson GenericDocument::Int64: pushes a new value holding the signed 64-bit number onto the parse stack.

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Data_1404CD030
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

struct GenericValue_1404CD030
{
    Data_1404CD030 data_;

    GenericValue_1404CD030(long long i64) : data_()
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

struct Stack_1404CD0E0
{
    void* pAllocator;                           // 0x00
    void* pOwnAllocator;                        // 0x08
    char* pStack;                               // 0x10
    char* pStackTop;                            // 0x18
    char* pStackEnd;                            // 0x20
};

void sub_00000001404CD4F0(Stack_1404CD0E0* pStack);   // 0x00000001404CD4F0

struct Document_1404CD030
{
    char aUnk00[0x20];
    Stack_1404CD0E0 tStack;                     // 0x20
};

// 0x00000001404CD030
bool sub_00000001404CD030(Document_1404CD030* pDocument, long long i64)
{
    Stack_1404CD0E0* pStack = &pDocument->tStack;
    if ((long long)sizeof(GenericValue_1404CD030) > pStack->pStackEnd - pStack->pStackTop)
        sub_00000001404CD4F0(pStack);
    void* pTop = pStack->pStackTop;
    pStack->pStackTop += sizeof(GenericValue_1404CD030);
    new (pTop) GenericValue_1404CD030(i64);
    return true;
}
