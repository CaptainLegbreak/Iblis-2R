// Returns the buffer at 0x20 of the installed owner, or a shared empty buffer (built on first use) when there
// is none.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Buffer_140077640
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

struct Owner_14075CAD0
{
    char unk0x00[0x20];
    Buffer_140077640 tBuffer;               // 0x20
};
extern Owner_14075CAD0* g_0000000141E0B618;   // 0x0000000141E0B618

void sub_000000014152B6D0();   // 0x000000014152B6D0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern Buffer_140077640 g_0000000141F78F28;   // 0x0000000141F78F28

struct Initializer_000000014075CAD0
{
    Initializer_000000014075CAD0()
    {
        g_0000000141F78F28.pData = 0;
        g_0000000141F78F28.nCount = 0;
        g_0000000141F78F28.nCapacity = 0;
        atexit(sub_000000014152B6D0);
    }
};

// 0x000000014075CAD0
Buffer_140077640* sub_000000014075CAD0()
{
    Owner_14075CAD0* pOwner = g_0000000141E0B618;
    if (!pOwner)
    {
        static Initializer_000000014075CAD0 s_tInit;
        return &g_0000000141F78F28;
    }
    return &pOwner->tBuffer;
}
