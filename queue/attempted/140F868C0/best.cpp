typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
extern const char g_00000001417B5B10[];   // 0x00000001417B5B10

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Object_140F868C0;
void sub_0000000140F86600(Object_140F868C0* pObject);   // 0x0000000140F86600

struct Object_140F868C0
{
    const void* pVtbl;              // 0x00
    int nFirst;                     // 0x08
    int nSecond;                    // 0x0C
    int nThird;                     // 0x10
    unsigned short nFlags;          // 0x14
    int nFourth;                    // 0x18
    unsigned char aUnknown1C[0x1C];
    void* pFirst;                   // 0x38
    void* pSecond;                  // 0x40
    void* pThird;                   // 0x48

    Object_140F868C0()
    {
        sub_0000000140F86600(this);
        nFirst = 0;
        nSecond = 0;
        nFourth = 0;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        nThird = 0;
        nFlags = 0;
        pVtbl = g_00000001417B5B10;
    }
};

// Allocates and constructs the object: base setup, cleared fields, then its vtable.
// 0x0000000140F868C0
Object_140F868C0* sub_0000000140F868C0()
{
    void* pMemory;
    if (g_0000000141DE7268)
        pMemory = g_0000000141DE7268(0x50, 8, 0);
    else
        pMemory = sub_00000001407E2F70(0x50, 8, 0);
    return new (pMemory) Object_140F868C0;
}
