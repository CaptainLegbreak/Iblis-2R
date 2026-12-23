extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// An empty array: no storage, size or capacity.
struct Array_14051A070
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    __forceinline Array_14051A070() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct ArraySlot_14051A070
{
    void* pUnused;                          // 0x00 (left as it is)
    Array_14051A070 tArray;                 // 0x08
    __forceinline ArraySlot_14051A070() {}
};
struct __declspec(align(16)) Tables_14051A070
{
    Array_14051A070 a0, a1, a2, a3, a4, a5, a6, a7, a8, a9;   // 0x000
    ArraySlot_14051A070 b0, b1, b2;         // 0x0F0
    __forceinline Tables_14051A070() {}
};
extern Tables_14051A070 g_0000000141F963C0;   // 0x0000000141F963C0
// iblis: differs the tables behind the address, aligned as here; the unit that frees them takes it as bytes
void sub_00000001415B4450();   // 0x00000001415B4450
struct Initializer_14051A070
{
    __forceinline Initializer_14051A070()
    {
        new (&g_0000000141F963C0) Tables_14051A070;
        atexit(sub_00000001415B4450);
    }
};
// Returns the tables, clearing them and registering their release at exit on first use.
// 0x000000014051A070
Tables_14051A070* sub_000000014051A070()
{
    static Initializer_14051A070 s_tInit;
    return &g_0000000141F963C0;
}
