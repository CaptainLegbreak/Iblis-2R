// iblis: std:c++17
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void FreeMemory(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A counted object. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
class RefObject_000000014152BA30
{
public:
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            FreeMemory(this);
        }
    }
};

extern RefObject_000000014152BA30* g_0000000141D3AF50;   // 0x0000000141D3AF50

struct Ref_14077A100
{
    RefObject_000000014152BA30* pShared;    // 0x00
    __forceinline Ref_14077A100(RefObject_000000014152BA30* p) : pShared(p) { pShared->AddRef(); }
    Ref_14077A100(const Ref_14077A100& t);
    __forceinline ~Ref_14077A100() {}
};

bool sub_0000000140779D20(Ref_14077A100* pPack);   // 0x0000000140779D20
// iblis: differs the definition takes the counted pointer by value, which arrives as an address, and lets go of it itself
void sub_000000014077E190(void* pInfo);   // 0x000000014077E190
struct Registry_000000014077E060;
Registry_000000014077E060* sub_000000014077E060(Registry_000000014077E060* pThis);   // 0x000000014077E060
struct Array_140773140;
void sub_0000000140773140(Array_140773140* self);   // 0x0000000140773140
struct Array_1407735F0;
void sub_00000001407735F0(Array_1407735F0* self);   // 0x00000001407735F0
struct Array_140773520;
void sub_0000000140773520(Array_140773520* self);   // 0x0000000140773520

extern long long g_0000000141CF8E30;   // 0x0000000141CF8E30
extern long long g_0000000141CF8E38;   // 0x0000000141CF8E38
extern long long g_0000000141CF8E40;   // 0x0000000141CF8E40
extern long long g_0000000141CF8E48;   // 0x0000000141CF8E48
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
struct Pair_140776500;
extern Pair_140776500* g_0000000141CF8040;   // 0x0000000141CF8040
extern Pair_140776500* g_0000000141CF8048;   // 0x0000000141CF8048

// A registered class: its record and the names found for it.
__forceinline void DropClass(long long& nInfo, long long& nNames)
{
    if (nNames)
    {
        sub_000000014077E190((void*)nInfo);
        nInfo = 0;
        if (nNames)
        {
            Registry_000000014077E060* p = (Registry_000000014077E060*)nNames;
            sub_000000014077E060(p);
            FreeMemory(p);
        }
        nNames = 0;
    }
}

// Closes the compiler library: lets go of its blob cache, its two registered classes and its three tables.
// 0x00000001407768D0
void sub_00000001407768D0()
{
    if (g_0000000141D3AF50)
    {
        Ref_14077A100 tPack(g_0000000141D3AF50);
        sub_0000000140779D20(&tPack);
        if (RefObject_000000014152BA30* p = g_0000000141D3AF50)
        {
            g_0000000141D3AF50 = nullptr;
            p->Release();
        }
    }
    DropClass(g_0000000141CF8E30, g_0000000141CF8E48);
    DropClass(g_0000000141CF8E38, g_0000000141CF8E40);
    if (Table_140776500* p = g_0000000141CF8038)
    {
        sub_0000000140773140(reinterpret_cast<Array_140773140*>(p));
        FreeMemory(p);
    }
    g_0000000141CF8038 = nullptr;
    if (Pair_140776500* p = g_0000000141CF8040)
    {
        sub_00000001407735F0(reinterpret_cast<Array_1407735F0*>(p));
        FreeMemory(p);
    }
    g_0000000141CF8040 = nullptr;
    if (Pair_140776500* p = g_0000000141CF8048)
    {
        sub_0000000140773520(reinterpret_cast<Array_140773520*>(p));
        FreeMemory(p);
    }
    g_0000000141CF8048 = nullptr;
}
