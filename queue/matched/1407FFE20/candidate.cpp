typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
// 0x0000000141756938
extern const char g_0000000141756938[];

inline void FreeBlock_1407FFE20(void* pBlock)
{
    if (pBlock)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBlock, 0);
        else
            sub_00000001407E3030(pBlock, 0);
    }
}

struct Base_1407FFE20
{
    const void* pVtbl;   // 0x00
    ~Base_1407FFE20() { pVtbl = g_0000000141756938; }
};

struct Buffers_1407FFE20 : Base_1407FFE20
{
    void* pFirst;    // 0x08
    void* p10;       // 0x10
    void* pSecond;   // 0x18
    ~Buffers_1407FFE20();   // 0x00000001407FFE20
};

// Frees both buffers, then leaves the object with its base vtable.
// 0x00000001407FFE20
Buffers_1407FFE20::~Buffers_1407FFE20()
{
    FreeBlock_1407FFE20(pSecond);
    FreeBlock_1407FFE20(pFirst);
}
