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
struct Shared_140F31A40
{
    virtual void* Destroy(unsigned int nFlags);
    std::atomic<int> nRefs;          // 0x08

    void AddRef() { nRefs++; }
};

inline void Release_140F31A40(Shared_140F31A40* pShared)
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

struct Object_140F55740;
Object_140F55740* sub_0000000140F55740(void* pMemory);   // 0x0000000140F55740
// iblis: differs the constructor, called as a function on the new memory (it returns the object, which is tested)
struct Object_140F55740 : Shared_140F31A40
{
    char pad10[0x48];
    void sub_0000000140F55980(void* pSource, void* pData, unsigned char nFlag);   // 0x0000000140F55980
    void Set(void* pSource, void* pData, unsigned char nFlag) { sub_0000000140F55980(pSource, pData, nFlag); }
};

struct NodeRef_140F31A40
{
    Object_140F55740* p;

    NodeRef_140F31A40() : p(nullptr) {}
    explicit NodeRef_140F31A40(Object_140F55740* pNew) : p(pNew) { p->AddRef(); }
    NodeRef_140F31A40(NodeRef_140F31A40&& tOther) : p(tOther.p) { tOther.p = nullptr; }
    ~NodeRef_140F31A40() { Release_140F31A40(p); }
    Object_140F55740* operator->() const { return p; }

    // For an empty reference: holds the node.
    void Hold(Object_140F55740* pNew)
    {
        if (pNew)
        {
            p = pNew;
            pNew->AddRef();
        }
    }
    Object_140F55740* Get() const { return p; }
    Object_140F55740* Hold2(Object_140F55740* q) { if (q) { p = q; q->AddRef(); } return p; }
    bool Hold3(Object_140F55740* q) { if (q) { p = q; q->AddRef(); return true; } return false; }
    void Swap(NodeRef_140F31A40& t) { Object_140F55740* q = p; p = t.p; t.p = q; }
    void Set(Object_140F55740* pNew)
    {
        if (p != pNew)
        {
            if (pNew)
                pNew->AddRef();
            Object_140F55740* const pOld = p;
            p = pNew;
            Release_140F31A40(pOld);
        }
    }
};

inline Object_140F55740* CreateNode()
{
    void* const pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x58, 8, 0) : sub_0000000140771E50(0x58, 8, 0);
    if (!pMemory)
        return nullptr;
    return sub_0000000140F55740(pMemory);
}

struct Owner_140F31A40
{
    char pad000[0x138];
    NodeRef_140F31A40 tNode;                // 0x138
    char pad140[0x160 - 0x140];
    unsigned char nFlag;                    // 0x160
    char pad161[7];
    void* pData;                            // 0x168
    char pad170[8];
    char aSource[8];                        // 0x178

    NodeRef_140F31A40 GetNode()
    {
        NodeRef_140F31A40 tNew;
        tNew.p = tNode.p; if (tNew.Hold2(tNew.p ? tNew.p : CreateNode())) tNew->sub_0000000140F55980(aSource, pData, nFlag);
        return tNew;
    }
};

// Returns the owner's shared object, creating it on first use and initialising it each time.
// 0x0000000140F31A40
Object_140F55740* sub_0000000140F31A40(Owner_140F31A40* pOwner)
{ Owner_140F31A40*& l_pOwner = pOwner;
    NodeRef_140F31A40 tNode = l_pOwner->GetNode();
    l_pOwner->tNode.Set(tNode.p);
    return tNode.p;
}
