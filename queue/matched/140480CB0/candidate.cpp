// rapidjson GenericDocument::Uint: pushes a new value holding the unsigned number onto the parse stack.

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Data_140480CB0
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

struct GenericValue_140480CB0
{
    Data_140480CB0 data_;

    GenericValue_140480CB0(unsigned int u) : data_()
    {
        data_.n.u64 = u;
        data_.f.flags = (u & 0x80000000) ? 0x1D6 : (0x1D6 | 0x20);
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

struct Document_140480CB0
{
    char aUnk00[0x20];
    Stack_140480CB0 tStack;                     // 0x20
};

// 0x0000000140480CB0
bool sub_0000000140480CB0(Document_140480CB0* pDocument, unsigned int u)
{
    Stack_140480CB0* pStack = &pDocument->tStack;
    if ((long long)sizeof(GenericValue_140480CB0) > pStack->pStackEnd - pStack->pStackTop)
        sub_00000001404810C0(pStack);
    void* pTop = pStack->pStackTop;
    pStack->pStackTop += sizeof(GenericValue_140480CB0);
    new (pTop) GenericValue_140480CB0(u);
    return true;
}
