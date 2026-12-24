typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

inline void Free_14078C550(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Registry_14078C550
{
    char unk0x00[0x08];
    void* pBuffer;                          // 0x08

    ~Registry_14078C550();
};
struct Table_140EB9A20;
void sub_000000014078C610(Table_140EB9A20* self);   // 0x000000014078C610

inline Registry_14078C550::~Registry_14078C550()
{
    sub_000000014078C610((Table_140EB9A20*)this);
    if (pBuffer)
    {
        Free_14078C550(pBuffer);
        pBuffer = nullptr;
    }
}

struct Service_14078C550
{
    virtual void Destroy(int nFlags);
};

struct ClassMap;
extern ClassMap* g_0000000141CFAF30;   // 0x0000000141CFAF30
extern Service_14078C550* g_0000000141CFAF28;   // 0x0000000141CFAF28

// Tears down the two globals: the registry (with its buffer) and the service.
// 0x000000014078C550
void sub_000000014078C550()
{
    if (Registry_14078C550* pRegistry = (Registry_14078C550*)((void*)g_0000000141CFAF30))
    {
        pRegistry->~Registry_14078C550();
        Free_14078C550(pRegistry);
    }
    g_0000000141CFAF30 = (ClassMap*)nullptr;
    if (Service_14078C550* pService = g_0000000141CFAF28)
    {
        pService->Destroy(0);
        Free_14078C550(pService);
    }
    g_0000000141CFAF28 = nullptr;
}
