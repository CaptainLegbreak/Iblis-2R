// 0x0000000140FD4420  creates a reference-counted request bound to an owner and returns a reference to it.

extern "C" long _InterlockedIncrement(long volatile* pValue);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417B9D40[];   // 0x00000001417B9D40

struct Owner_140FD4420
{
    char pad0x000[0x08];
    long volatile nRefs;            // 0x08
    char pad0x00C[0x144];
    int nPriority;                  // 0x150
};

struct OwnerRef_140FD4420
{
    Owner_140FD4420* p;
    OwnerRef_140FD4420(Owner_140FD4420* pOwner) : p(pOwner)
    {
        if (p != nullptr)
            _InterlockedIncrement(&p->nRefs);
    }
};

struct RefCounted_140FD4420
{
    const void* pVtbl;              // 0x00
    long volatile nRefs;            // 0x08
    long nWeakRefs;                 // 0x0C
    RefCounted_140FD4420* pSelf;    // 0x10
    RefCounted_140FD4420() : nRefs(0), nWeakRefs(0)
    {
        pVtbl = g_00000001417BC638;
        pSelf = this;
    }
};

struct Request_140FD4420 : RefCounted_140FD4420
{
    void* pTarget;                  // 0x18
    OwnerRef_140FD4420 owner;       // 0x20
    int nType;                      // 0x28
    int nFlags;                     // 0x2C
    void* pResult;                  // 0x30
    int nPriority;                  // 0x38
    Request_140FD4420(void* pTarget_, Owner_140FD4420* pOwner, int nType_, int nFlags_)
        : pTarget(pTarget_), owner(pOwner), nType(nType_), nFlags(nFlags_)
    {
        pVtbl = g_00000001417B9D40;
        pResult = nullptr;
        nPriority = 1;
        if (owner.p != nullptr)
            nPriority = owner.p->nPriority;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct RequestRef_140FD4420
{
    Request_140FD4420* p;
    RequestRef_140FD4420(Request_140FD4420* pRequest) : p(pRequest)
    {
        if (p != nullptr)
            _InterlockedIncrement(&p->nRefs);
    }
    RequestRef_140FD4420(const RequestRef_140FD4420& other) : p(other.p)
    {
        if (p != nullptr)
            _InterlockedIncrement(&p->nRefs);
    }
};

// 0x0000000140FD4420
RequestRef_140FD4420 sub_0000000140FD4420(void* pTarget, Owner_140FD4420* pOwner, int nType, int nFlags)
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x40, 8, 0) : sub_00000001407E2F70(0x40, 8, 0);
    return RequestRef_140FD4420(pMemory ? new (pMemory) Request_140FD4420(pTarget, pOwner, nType, nFlags) : nullptr);
}
