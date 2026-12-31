#include <cstring>
struct D2Interface1415D45B0Strc
{
    virtual void a();
    virtual void* Allocate(unsigned long long, unsigned long long);
    virtual void c();
    virtual void d();
    virtual void Free(void*);
};
extern D2Interface1415D45B0Strc* g_0000000141D6B9B0; // 0x0000000141D6B9B0
extern void* g_0000000141D6B9B8;                     // 0x0000000141D6B9B8
extern unsigned g_0000000141D6B9C0;                  // 0x0000000141D6B9C0
// iblis: differs the others hold this unsigned count in a pointer and read its low half
extern unsigned g_0000000141D6B9C4;                  // 0x0000000141D6B9C4
template <class T> inline const T& Max(const T& a, const T& b)
{
    return a > b ? a : b;
}
inline unsigned CapacityFor_140C24090(unsigned required)
{
    unsigned capacity = g_0000000141D6B9C4 + (g_0000000141D6B9C4 >> 1);
    return Max(8u, Max(required, capacity));
}
inline void* AllocateEntries_140C24090(unsigned count)
{
    return g_0000000141D6B9B0->Allocate((unsigned long long)count * 8, 4);
}
// Makes room for the required number of 8-byte entries: half as much again as before, 8 at least; copies the entries
// over and frees the old ones.
// 0x0000000140C24090
void sub_0000000140C24090(void*, unsigned required)
{
    if (required > g_0000000141D6B9C4)
    {
        const unsigned& capacity = CapacityFor_140C24090(required);
        const auto& data = AllocateEntries_140C24090(capacity);
        const unsigned long long& count = g_0000000141D6B9C0;
        if (count)
            memcpy(data, g_0000000141D6B9B8, count * 8);
        g_0000000141D6B9B0->Free(g_0000000141D6B9B8);
        g_0000000141D6B9B8 = data;
        g_0000000141D6B9C4 = capacity;
    }
}
