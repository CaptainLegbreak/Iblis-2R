// 0x0000000140F50150  creates a reference-counted request bound to an owner and returns a reference to it.

extern "C" long _InterlockedIncrement(long volatile* pValue);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CC768[];   // 0x00000001416CC768

struct Owner_140F50150
{
    char pad0x000[0x08];
    long volatile nRefs;            // 0x08
    char pad0x00C[0x144];
    int nPriority;                  // 0x150
};

struct OwnerRef_140F50150
{
    Owner_140F50150* p;
    OwnerRef_140F50150(Owner_140F50150* pOwner) : p(pOwner)
    {
        if (p != nullptr)
            _InterlockedIncrement(&p->nRefs);
    }
};

struct RefCounted_140F50150
{
    const void* pVtbl;              // 0x00
    long volatile nRefs;            // 0x08
    long nWeakRefs;                 // 0x0C
    RefCounted_140F50150* pSelf;    // 0x10
    RefCounted_140F50150() : nRefs(0), nWeakRefs(0)
    {
        pVtbl = g_00000001416CF058;
        pSelf = this;
    }
};

struct Request_140F50150 : RefCounted_140F50150
{
    void* pTarget;                  // 0x18
    OwnerRef_140F50150 owner;       // 0x20
    int nType;                      // 0x28
    int nFlags;                     // 0x2C
    void* pResult;                  // 0x30
    int nPriority;                  // 0x38
    Request_140F50150(void* pTarget_, Owner_140F50150* pOwner, int nType_, int nFlags_)
        : pTarget(pTarget_), owner(pOwner), nType(nType_), nFlags(nFlags_)
    {
        pVtbl = g_00000001416CC768;
        pResult = nullptr;
        nPriority = 1;
        if (owner.p != nullptr)
            nPriority = owner.p->nPriority;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct RequestRef_140F50150
{
    Request_140F50150* p;
    RequestRef_140F50150(Request_140F50150* pRequest) : p(pRequest)
    {
        if (p != nullptr)
            _InterlockedIncrement(&p->nRefs);
    }
    RequestRef_140F50150(const RequestRef_140F50150& other) : p(other.p)
    {
        if (p != nullptr)
            _InterlockedIncrement(&p->nRefs);
    }
};

// 0x0000000140F50150
RequestRef_140F50150 sub_0000000140F50150(void* pTarget, Owner_140F50150* pOwner, int nType, int nFlags)
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x40, 8, 0) : sub_0000000140771E50(0x40, 8, 0);
    return RequestRef_140F50150(pMemory ? new (pMemory) Request_140F50150(pTarget, pOwner, nType, nFlags) : nullptr);
}
