// iblis: std:c++17
// Looks the resource up; unless it is already in state 4 or flagged, starts its loading with a reference to it.
// Returns another reference to the resource, or null when there is none.
#include <atomic>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Resource_14058B720
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    // An atomic load between the compiler barriers of its header.
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void sub_000000014091C340(Resource_14058B720* pShared);   // 0x000000014091C340
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Resource_14058B720* pShared;            // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    ~RefPtr()
    {
        if (pShared)
            sub_000000014091C340(pShared);
    }
};

struct Lookup_14058B720
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
// The argument copy of a reference; the callee releases it.
struct Texture_1409541D0
{
    Resource_14058B720* p;                  // 0x00

    Texture_1409541D0(const RefPtr& t) : p(t.pShared)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};
struct Owner_1409541D0
{
    void* p;                                // 0x00
};
void sub_00000001409541D0(Texture_1409541D0* pTexture, Owner_1409541D0* pOwner);   // 0x00000001409541D0
// iblis: differs both classes go by address; written out because the null owner sits in the home of an unused argument

struct Table_14058B720
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_14058B720 sub_00000001405AD0C0(void* pArg1, void* pArg2);   // 0x00000001405AD0C0
    RefPtr sub_000000014058B720(void* pArg1, void* pArg2, Owner_1409541D0 tNone);
};

// 0x000000014058B720
RefPtr Table_14058B720::sub_000000014058B720(void* pArg1, void* pArg2, Owner_1409541D0 tNone)
{
    const Lookup_14058B720 tFound = sub_00000001405AD0C0(pArg1, pArg2);
    if (!tFound.tShared.pShared)
        return RefPtr();
    if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
    {
        tNone.p = nullptr;
        Texture_1409541D0 tCopy(tFound.tShared);
        sub_00000001409541D0(&tCopy, &tNone);
    }
    return tFound.tShared;
}
