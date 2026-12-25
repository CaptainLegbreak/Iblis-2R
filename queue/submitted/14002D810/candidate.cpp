// iblis: std:c++17
#include <cstring>
#include <initializer_list>
#pragma function(memcpy)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Range_00000001400947B0 { int nBase; int nUnused; int nStep; int nStart; };
extern Range_00000001400947B0* g_0000000141D22768;   // 0x0000000141D22768
extern unsigned long long g_0000000141D22770;   // 0x0000000141D22770
extern unsigned long long g_0000000141D22778;   // 0x0000000141D22778
void sub_000000014151FC30();   // 0x000000014151FC30
extern "C" int atexit(void (__cdecl* pFunc)(void));

inline void Assign_14002D810(const Range_00000001400947B0* pFrom, unsigned long long nCount)
{
    g_0000000141D22768 = static_cast<Range_00000001400947B0*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(Range_00000001400947B0), 16));
    g_0000000141D22778 = nCount;
    memcpy(g_0000000141D22768, pFrom, nCount * sizeof(Range_00000001400947B0));
    g_0000000141D22770 = nCount;
}
inline void Assign_14002D810(std::initializer_list<Range_00000001400947B0> tFrom)
{
    Assign_14002D810(tFrom.begin(), tFrom.size());
}

// Sets up the table of ranges, highest start first.
// 0x000000014002D810
void sub_000000014002D810()
{
    Assign_14002D810(
    {
        { 0xD8, 0x0F, 6, 0x56 },
        { 0x90, 0x12, 4, 0x44 },
        { 0x48, 0x18, 3, 0x2C },
        { 0x1E, 0x15, 2, 0x17 },
        { 0x08, 0x16, 1, 0x01 },
        { 0x00, 0x01, 8, 0x00 },
    });
    atexit(sub_000000014151FC30);
}
