extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50

typedef void (*Free_141549E50)(void* pMemory, int nFlags);
extern Free_141549E50 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140F23E70
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct Ref_140F23E70
{
    Shared_140F23E70* pShared;       // 0x00
};
Ref_140F23E70* sub_0000000140F23E70(Ref_140F23E70* pThis, Shared_140F23E70* pShared);   // 0x0000000140F23E70

struct Object_0000000140F1EF50;
Object_0000000140F1EF50* sub_0000000140F1EF50(Object_0000000140F1EF50* pThis);   // 0x0000000140F1EF50

// The object 0x140F1EF50 constructs: ref-counted, with a shared reference at +0x18 and two links at +0x20/+0x28.
struct Node_140F239F0 : Shared_140F23E70
{
    char unk0C[0x18 - 0x0C];
    Ref_140F23E70 tSource;           // 0x18
    void* pFirst;                    // 0x20
    void* pLast;                     // 0x28
};

static inline void Release_140F239F0(Shared_140F23E70* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct NodeRef_140F239F0
{
    Node_140F239F0* p;
    NodeRef_140F239F0() : p(nullptr) {}
    ~NodeRef_140F239F0() { Release_140F239F0(p); }
    void Set(Node_140F239F0* pNew)
    {
        Node_140F239F0* pOld = p;
        if (pNew == pOld)
            return;
        if (pNew)
        {
            _InterlockedIncrement(&pNew->nRefs);
            pOld = p;
        }
        p = pNew;
        Release_140F239F0(pOld);
    }
};

struct Owner_140F239F0
{
    char unk000[0x138];
    NodeRef_140F239F0 tNode;         // 0x138
    char unk140[0x158 - 0x140];
    char tList[0x238 - 0x158];       // 0x158
    Shared_140F23E70* pSource;       // 0x238
};

// Returns the owner's node, creating it when the owner has a source: the node takes a reference to the source
// and both of its links point at the owner's list. With no source the owner's node is dropped and null returned.
// 0x0000000140F239F0
Node_140F239F0* sub_0000000140F239F0(Owner_140F239F0* pOwner)
{
    NodeRef_140F239F0 tNode;
    if (pOwner->pSource)
    {
        Node_140F239F0* pNode = pOwner->tNode.p;
        if (!pNode)
        {
            void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x40, 8, 0) : sub_0000000140771E50(0x40, 8, 0);
            if (pMemory)
                pNode = reinterpret_cast<Node_140F239F0*>(sub_0000000140F1EF50(static_cast<Object_0000000140F1EF50*>(pMemory)));
        }
        if (pNode)
        {
            tNode.p = pNode;
            _InterlockedIncrement(&pNode->nRefs);
            sub_0000000140F23E70(&pNode->tSource, pOwner->pSource);
            pNode->pFirst = pOwner->tList;
            pNode->pLast = pOwner->tList;
        }
    }
    pOwner->tNode.Set(tNode.p);
    return tNode.p;
}
