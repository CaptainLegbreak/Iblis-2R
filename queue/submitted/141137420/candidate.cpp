typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Message_0000000141175800
{
    void** pVtbl;                    // 0x00
    void* internal_metadata;         // 0x08
    unsigned int has_bits;           // 0x10
    int nCachedSize;                 // 0x14
    int f_18;                        // 0x18
    int f_1C;                        // 0x1C

    __forceinline Message_0000000141175800(const Message_0000000141175800& from) : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Message_00000001411765B0
{
    void** pVtbl;                    // 0x00
    void* internal_metadata;         // 0x08
    unsigned int has_bits;           // 0x10
    int nCachedSize;                 // 0x14
    int f_18;                        // 0x18
    int f_1C;                        // 0x1C
    int f_20;                        // 0x20

    __forceinline Message_00000001411765B0(const Message_00000001411765B0& from) : pVtbl(g_00000001417CBF80), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
};

struct Wrapper_141137420
{
    Message_0000000141175800 tA;     // 0x00
    Message_00000001411765B0 tB;     // 0x20

    __forceinline Wrapper_141137420(const Wrapper_141137420& from)
        : tA(from.tA), tB(from.tB)
    {
    }
};

// 0x0000000141137420
Wrapper_141137420* sub_0000000141137420(Wrapper_141137420* pThis, const Wrapper_141137420* pFrom)
{
    ::new (pThis) Wrapper_141137420(*pFrom);
    return pThis;
}
