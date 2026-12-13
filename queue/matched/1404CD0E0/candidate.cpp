// rapidjson GenericDocument::Uint: pushes a new value holding the unsigned number onto the parse stack.

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Data_1404CD0E0
{
    struct
    {
        unsigned long long u64;                 // 0x00
    } n;
    struct
    {
        char aPayload[14];
        unsigned short flags;                   // 0x0E
    } f;
};

struct GenericValue_1404CD0E0
{
    Data_1404CD0E0 data_;

    GenericValue_1404CD0E0(unsigned int u) : data_()
    {
        data_.n.u64 = u;
        data_.f.flags = (u & 0x80000000) ? 0x1D6 : (0x1D6 | 0x20);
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

struct Document_1404CD0E0
{
    char aUnk00[0x20];
    Stack_1404CD0E0 tStack;                     // 0x20
};

// 0x00000001404CD0E0
bool sub_00000001404CD0E0(Document_1404CD0E0* pDocument, unsigned int u)
{
    Stack_1404CD0E0* pStack = &pDocument->tStack;
    if ((long long)sizeof(GenericValue_1404CD0E0) > pStack->pStackEnd - pStack->pStackTop)
        sub_00000001404CD4F0(pStack);
    void* pTop = pStack->pStackTop;
    pStack->pStackTop += sizeof(GenericValue_1404CD0E0);
    new (pTop) GenericValue_1404CD0E0(u);
    return true;
}
