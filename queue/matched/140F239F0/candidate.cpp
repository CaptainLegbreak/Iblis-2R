#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// An object with a count of its references.
struct Shared_140F23E70
{
    virtual void* Destroy(unsigned int nFlags);
    std::atomic<int> nRefs;          // 0x08

    void AddRef() { nRefs++; }
};

inline void Release_140F239F0(Shared_140F23E70* pShared)
{
    if (pShared && pShared->nRefs-- == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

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
    char pad10[8];
    Ref_140F23E70 tSource;           // 0x18
    void* pFirst;                    // 0x20
    void* pLast;                     // 0x28

    void SetSource(Shared_140F23E70* pSource) { sub_0000000140F23E70(&tSource, pSource); }
    void SetLinks(void* pList)
    {
        pFirst = pList;
        pLast = pList;
    }
};

struct NodeRef_140F239F0
{
    Node_140F239F0* p;

    NodeRef_140F239F0() : p(nullptr) {}
    NodeRef_140F239F0(NodeRef_140F239F0&& tOther) : p(tOther.p) { tOther.p = nullptr; }
    ~NodeRef_140F239F0() { Release_140F239F0(p); }
    Node_140F239F0* operator->() const { return p; }

    // For an empty reference: holds the node.
    void Hold(Node_140F239F0* pNew)
    {
        if (pNew)
        {
            p = pNew;
            pNew->AddRef();
        }
    }
    void Set(Node_140F239F0* pNew)
    {
        if (p != pNew)
        {
            if (pNew)
                pNew->AddRef();
            Node_140F239F0* const pOld = p;
            p = pNew;
            Release_140F239F0(pOld);
        }
    }
};

inline Node_140F239F0* CreateNode()
{
    void* const pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x40, 8, 0) : sub_0000000140771E50(0x40, 8, 0);
    if (!pMemory)
        return nullptr;
    return reinterpret_cast<Node_140F239F0*>(sub_0000000140F1EF50(static_cast<Object_0000000140F1EF50*>(pMemory)));
}

struct Owner_140F239F0
{
    char unk000[0x138];
    NodeRef_140F239F0 tNode;         // 0x138
    char unk140[0x158 - 0x140];
    char tList[0x238 - 0x158];       // 0x158
    Shared_140F23E70* pSource;       // 0x238

    NodeRef_140F239F0 GetNode()
    {
        NodeRef_140F239F0 tNew;
        if (pSource)
        {
            tNew.Hold(tNode.p ? tNode.p : CreateNode());
            if (tNew.p)
            {
                tNew->SetSource(pSource);
                tNew->SetLinks(tList);
            }
        }
        return tNew;
    }
};

// Returns the owner's node, creating it when the owner has a source: the node takes a reference to the source
// and both of its links point at the owner's list. With no source the owner's node is dropped and null returned.
// 0x0000000140F239F0
Node_140F239F0* sub_0000000140F239F0(Owner_140F239F0* pOwner)
{
    NodeRef_140F239F0 tNode = pOwner->GetNode();
    pOwner->tNode.Set(tNode.p);
    return tNode.p;
}
