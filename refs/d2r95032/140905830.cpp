// Pins the shared object reached through the owner, runs 0x140F04F70 on it, drops the reference (destroying and
// freeing the object when it was the last), then clears the field at 0x24.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

struct Shared_140905830
{
    virtual void Destroy(int nFlags);
    long nRefCount;   // 0x08
};
struct Object_140953100;
void sub_0000000140F04F70(Object_140953100* pObject, int nFlags);   // 0x0000000140F04F70

inline void Free_140905830(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Ptr_140905830
{
    Shared_140905830* p;
    Ptr_140905830(const Ptr_140905830& rOther) : p(rOther.p) { if (p) _InterlockedIncrement(&p->nRefCount); }
    ~Ptr_140905830()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy(0);
            Free_140905830(p);
        }
    }
};
struct Inner_140905830 { unsigned char pad[0x18]; Ptr_140905830 tShared; };
struct Owner_140905830 { Inner_140905830* pInner; unsigned char pad08[0x1C]; int nValue; };

// 0x0000000140905830
void sub_0000000140905830(Owner_140905830* pOwner)
{
    {
        Ptr_140905830 tShared(pOwner->pInner->tShared);
        if (tShared.p)
            sub_0000000140F04F70(reinterpret_cast<Object_140953100*>(tShared.p), 0);
    }
    pOwner->nValue = 0;
}
