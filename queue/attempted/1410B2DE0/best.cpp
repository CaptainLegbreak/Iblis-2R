typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_00000001410F1350
{
    void** pVtbl;                    // 0x00
    void* internal_metadata;         // 0x08
    unsigned int has_bits;           // 0x10
    int nCachedSize;                 // 0x14
    int f_18;                        // 0x18
    int f_1C;                        // 0x1C

    __forceinline Message_00000001410F1350(const Message_00000001410F1350& from) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Message_00000001410F2100
{
    void** pVtbl;                    // 0x00
    void* internal_metadata;         // 0x08
    unsigned int has_bits;           // 0x10
    int nCachedSize;                 // 0x14
    int f_18;                        // 0x18
    int f_1C;                        // 0x1C
    int f_20;                        // 0x20

    __forceinline Message_00000001410F2100(const Message_00000001410F2100& from) : pVtbl(g_00000001416DE220), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
};

struct Wrapper_1410B2DE0
{
    Message_00000001410F1350 tA;     // 0x00
    Message_00000001410F2100 tB;     // 0x20

    __forceinline Wrapper_1410B2DE0(const Wrapper_1410B2DE0& from)
        : tA(from.tA), tB(from.tB)
    {
    }
};

// 0x00000001410B2DE0
Wrapper_1410B2DE0* sub_00000001410B2DE0(Wrapper_1410B2DE0* pThis, const Wrapper_1410B2DE0* pFrom)
{
    ::new (pThis) Wrapper_1410B2DE0(*pFrom);
    return pThis;
}
