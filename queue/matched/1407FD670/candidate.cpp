typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

inline void Free_1407FD670(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Registry_1407FD670
{
    char unk0x00[0x08];
    void* pBuffer;                          // 0x08

    ~Registry_1407FD670();
};
struct Table_140F3DD50;
void sub_00000001407FD730(Table_140F3DD50* self);   // 0x00000001407FD730

inline Registry_1407FD670::~Registry_1407FD670()
{
    sub_00000001407FD730((Table_140F3DD50*)this);
    if (pBuffer)
    {
        Free_1407FD670(pBuffer);
        pBuffer = nullptr;
    }
}

struct Service_1407FD670
{
    virtual void Destroy(int nFlags);
};

struct ClassMap;
extern ClassMap* g_0000000141DEA130;   // 0x0000000141DEA130
extern Service_1407FD670* g_0000000141DEA138;   // 0x0000000141DEA138

// Tears down the two globals: the registry (with its buffer) and the service.
// 0x00000001407FD670
void sub_00000001407FD670()
{
    if (Registry_1407FD670* pRegistry = (Registry_1407FD670*)((void*)g_0000000141DEA130))
    {
        pRegistry->~Registry_1407FD670();
        Free_1407FD670(pRegistry);
    }
    g_0000000141DEA130 = (ClassMap*)nullptr;
    if (Service_1407FD670* pService = g_0000000141DEA138)
    {
        pService->Destroy(0);
        Free_1407FD670(pService);
    }
    g_0000000141DEA138 = nullptr;
}
