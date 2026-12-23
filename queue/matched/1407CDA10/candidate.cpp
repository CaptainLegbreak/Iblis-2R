// Returns the buffer at 0x20 of the installed owner, or a shared empty buffer (built on first use) when there
// is none.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Buffer_1400863A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

struct Owner_1407CDA10
{
    char unk0x00[0x20];
    Buffer_1400863A0 tBuffer;               // 0x20
};
extern Owner_1407CDA10* g_0000000141EFA888;   // 0x0000000141EFA888

void sub_00000001415B9E70();   // 0x00000001415B9E70
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern void* g_0000000142068518;   // 0x0000000142068518
// iblis: differs here the shared empty buffer is used as a whole; the other unit declares only its first pointer

struct Initializer_00000001407CDA10
{
    Initializer_00000001407CDA10()
    {
        (*(Buffer_1400863A0*)&g_0000000142068518).pData = 0;
        (*(Buffer_1400863A0*)&g_0000000142068518).nCount = 0;
        (*(Buffer_1400863A0*)&g_0000000142068518).nCapacity = 0;
        atexit(sub_00000001415B9E70);
    }
};

// 0x00000001407CDA10
Buffer_1400863A0* sub_00000001407CDA10()
{
    Owner_1407CDA10* pOwner = g_0000000141EFA888;
    if (!pOwner)
    {
        static Initializer_00000001407CDA10 s_tInit;
        return ((Buffer_1400863A0*)&g_0000000142068518);
    }
    return &pOwner->tBuffer;
}
