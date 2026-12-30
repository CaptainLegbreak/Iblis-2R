#include <intrin.h>
#include <atomic>
#include <utility>
#include <ciso646>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory && the flags, since it stands in for the hook
__forceinline void Free_14077F310(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);       // 0x00
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

extern bool g_0000000141CF8316;   // 0x0000000141CF8316
__forceinline void Release_14077F310(Shared_00000001405A5060* p)
{
    if (p && (*(std::atomic<int>*)&p->nRefs)-- == 1)
    {
        p->Destroy(0);
        Free_14077F310(p);
    }
}
struct RefObject_000000014152BCA0;
struct Ref_14077F310 : SharedRef_00000001405A5060
{
    __forceinline Ref_14077F310() { pShared = nullptr; }
    __forceinline Ref_14077F310(const Ref_14077F310& t) { pShared = t.pShared; if (pShared) _InterlockedIncrement(&pShared->nRefs); }
    __forceinline Ref_14077F310(Ref_14077F310&& t) { pShared = t.pShared; t.pShared = nullptr; }
    __forceinline ~Ref_14077F310() { Release_14077F310(pShared); }
    __forceinline void operator=(const Ref_14077F310& t) { sub_00000001405AD780(this, t.pShared); }
    __forceinline void operator=(Ref_14077F310&& t)
    {
        std::swap(pShared, t.pShared);
        t.Clear();
    }
    __forceinline void Clear() { sub_00000001405AD780(this, nullptr); }
};
struct Service_14077F310 : Shared_00000001405A5060
{
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Start(Ref_14077F310* pOut);        // 0x48
};
extern RefObject_000000014152BCA0* g_0000000141D3BC28;   // 0x0000000141D3BC28
__forceinline Ref_14077F310& Current_14077F310() { return *reinterpret_cast<Ref_14077F310*>(&g_0000000141D3BC28); }
Ref_14077F310 sub_000000014077F4A0(int nUnused1, int nUnused2, int nUnused3, int nUnused4);   // 0x000000014077F4A0

// Sets the service that everyone uses, or for none makes the default one, and starts it.
// 0x000000014077F310
void sub_000000014077F310(Ref_14077F310 tNew)
{
    if (Current_14077F310().pShared && Current_14077F310().pShared == tNew.pShared)
        return;
    if (tNew.pShared)
    {
        Current_14077F310() = tNew;
        g_0000000141CF8316 = false;
    }
    else
    {
        if (!g_0000000141CF8316)
            Current_14077F310().Clear();
        if (!Current_14077F310().pShared)
        {
            // The four numbers are dropped arguments; their values aren't known.
            Current_14077F310() = sub_000000014077F4A0(0, 0, 0, 0);
            g_0000000141CF8316 = true;
        }
    }
    if (Current_14077F310().pShared)
    {
        Ref_14077F310 tOut;
        static_cast<Service_14077F310*>(Current_14077F310().pShared)->Start(&tOut);
    }
}
