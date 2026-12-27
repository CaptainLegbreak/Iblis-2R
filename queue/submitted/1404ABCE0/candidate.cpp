extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// An empty array: no storage, size or capacity.
struct Array_1404ABCE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    __forceinline Array_1404ABCE0() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct ArraySlot_1404ABCE0
{
    void* pUnused;                          // 0x00 (left as it is)
    Array_1404ABCE0 tArray;                 // 0x08
    __forceinline ArraySlot_1404ABCE0() {}
};
struct __declspec(align(16)) Tables_1404ABCE0
{
    Array_1404ABCE0 a0, a1, a2, a3, a4, a5, a6, a7, a8, a9;   // 0x000
    ArraySlot_1404ABCE0 b0, b1, b2;         // 0x0F0
    __forceinline Tables_1404ABCE0() {}
};
extern Tables_1404ABCE0 g_0000000141EA6FB0;   // 0x0000000141EA6FB0
void sub_0000000141525CD0();   // 0x0000000141525CD0
struct Initializer_1404ABCE0
{
    __forceinline Initializer_1404ABCE0()
    {
        new (&g_0000000141EA6FB0) Tables_1404ABCE0;
        atexit(sub_0000000141525CD0);
    }
};
// Returns the tables, clearing them and registering their release at exit on first use.
// 0x00000001404ABCE0
Tables_1404ABCE0* sub_00000001404ABCE0()
{
    static Initializer_1404ABCE0 s_tInit;
    return &g_0000000141EA6FB0;
}
