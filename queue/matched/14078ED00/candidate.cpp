typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
// 0x00000001416697B8
extern const char g_00000001416697B8[];

inline void FreeBlock_14078ED00(void* pBlock)
{
    if (pBlock)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBlock, 0);
        else
            sub_0000000140771F10(pBlock, 0);
    }
}

struct Base_14078ED00
{
    const void* pVtbl;   // 0x00
    ~Base_14078ED00() { pVtbl = g_00000001416697B8; }
};

struct Buffers_14078ED00 : Base_14078ED00
{
    void* pFirst;    // 0x08
    void* p10;       // 0x10
    void* pSecond;   // 0x18
    ~Buffers_14078ED00();   // 0x000000014078ED00
};

// Frees both buffers, then leaves the object with its base vtable.
// 0x000000014078ED00
Buffers_14078ED00::~Buffers_14078ED00()
{
    FreeBlock_14078ED00(pSecond);
    FreeBlock_14078ED00(pFirst);
}
