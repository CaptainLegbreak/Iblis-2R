// Detaches the handle from its shared object: drops the object's user count, releases the handle's reference
// (destroying and freeing the object on the last one), clears the handle's fields, then releases whatever
// reference the handle still holds. Returns the handle.
#include <intrin.h>

typedef void (*Free_0000000140F0E210)(void* pMemory, int nFlags);
extern Free_0000000140F0E210 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F0E210
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;        // 0x08
    char pad0C[0x10];
    long volatile nUsers;       // 0x1C
};

static __forceinline void Release_0000000140F0E210(Shared_0000000140F0E210* pShared)
{
    if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct SharedPtr_0000000140F0E210
{
    Shared_0000000140F0E210* p;

    __forceinline ~SharedPtr_0000000140F0E210()
    {
        if (p)
            Release_0000000140F0E210(p);
    }
    __forceinline void Reset()
    {
        Shared_0000000140F0E210* q = p;
        if (q)
        {
            p = 0;
            Release_0000000140F0E210(q);
        }
    }
};

#pragma pack(push, 4)
struct Handle_0000000140F0E210
{
    SharedPtr_0000000140F0E210 tShared;  // 0x00
    int n08;                            // 0x08
    unsigned long long n0C;             // 0x0C
    int n14;                            // 0x14
    unsigned long long n18;             // 0x18

    __forceinline void Clear()
    {
        tShared.Reset();
        n0C = 0;
        n14 = 0;
        n18 = 0;
    }
    __forceinline ~Handle_0000000140F0E210()
    {
        if (tShared.p)
        {
            _InterlockedDecrement(&tShared.p->nUsers);
            Clear();
        }
    }
};
#pragma pack(pop)

// 0x0000000140F0E210
Handle_0000000140F0E210* sub_0000000140F0E210(Handle_0000000140F0E210* pThis)
{
    if (!pThis->tShared.p)
        return pThis;
    pThis->~Handle_0000000140F0E210();
    return pThis;
}
