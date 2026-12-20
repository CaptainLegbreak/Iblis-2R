extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

typedef void (*Free_1415D8670)(void* pMemory, int nFlags);
extern Free_1415D8670 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140FA81A0
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct Ref_140FA81A0
{
    Shared_140FA81A0* pShared;       // 0x00
};
Ref_140FA81A0* sub_0000000140FA81A0(Ref_140FA81A0* pThis, Shared_140FA81A0* pShared);   // 0x0000000140FA81A0

struct Object_0000000140FA3280;
Object_0000000140FA3280* sub_0000000140FA3280(Object_0000000140FA3280* pThis);   // 0x0000000140FA3280

// The object 0x140FA3280 constructs: ref-counted, with a shared reference at +0x18 and two links at +0x20/+0x28.
struct Node_140FA7D20 : Shared_140FA81A0
{
    char unk0C[0x18 - 0x0C];
    Ref_140FA81A0 tSource;           // 0x18
    void* pFirst;                    // 0x20
    void* pLast;                     // 0x28
};

static inline void Release_140FA7D20(Shared_140FA81A0* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct NodeRef_140FA7D20
{
    Node_140FA7D20* p;
    NodeRef_140FA7D20() : p(nullptr) {}
    ~NodeRef_140FA7D20() { Release_140FA7D20(p); }
    void Set(Node_140FA7D20* pNew)
    {
        Node_140FA7D20* pOld = p;
        if (pNew == pOld)
            return;
        if (pNew)
        {
            _InterlockedIncrement(&pNew->nRefs);
            pOld = p;
        }
        p = pNew;
        Release_140FA7D20(pOld);
    }
};

struct Owner_140FA7D20
{
    char unk000[0x138];
    NodeRef_140FA7D20 tNode;         // 0x138
    char unk140[0x158 - 0x140];
    char tList[0x238 - 0x158];       // 0x158
    Shared_140FA81A0* pSource;       // 0x238
};

// Returns the owner's node, creating it when the owner has a source: the node takes a reference to the source
// and both of its links point at the owner's list. With no source the owner's node is dropped and null returned.
// 0x0000000140FA7D20
Node_140FA7D20* sub_0000000140FA7D20(Owner_140FA7D20* pOwner)
{
    NodeRef_140FA7D20 tNode;
    if (pOwner->pSource)
    {
        Node_140FA7D20* pNode = pOwner->tNode.p;
        if (!pNode)
        {
            void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x40, 8, 0) : sub_00000001407E2F70(0x40, 8, 0);
            if (pMemory)
                pNode = reinterpret_cast<Node_140FA7D20*>(sub_0000000140FA3280(static_cast<Object_0000000140FA3280*>(pMemory)));
        }
        if (pNode)
        {
            tNode.p = pNode;
            _InterlockedIncrement(&pNode->nRefs);
            sub_0000000140FA81A0(&pNode->tSource, pOwner->pSource);
            pNode->pFirst = pOwner->tList;
            pNode->pLast = pOwner->tList;
        }
    }
    pOwner->tNode.Set(tNode.p);
    return tNode.p;
}
