#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);             // 0x00000001405AD780

struct Node_14078AF50;

// A counted reference to a node.
struct NodeRef_14078AF50
{
    Node_14078AF50* pNode;

    NodeRef_14078AF50() : pNode(nullptr) {}
    NodeRef_14078AF50(const NodeRef_14078AF50& t) : pNode(t.pNode)
    {
        if (pNode)
            _InterlockedIncrement(&((Shared_00000001405A5060*)pNode)->nRefs);
    }
    ~NodeRef_14078AF50()
    {
        Shared_00000001405A5060* p = (Shared_00000001405A5060*)pNode;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    void Assign(Node_14078AF50* p) { sub_00000001405AD780((SharedRef_00000001405A5060*)this, (Shared_00000001405A5060*)p); }
    Node_14078AF50* operator->() const { return pNode; }
    explicit operator bool() const { return pNode != nullptr; }
};

struct Node_14078AF50
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    NodeRef_14078AF50 tFirst;               // 0x10
    NodeRef_14078AF50 tSecond;              // 0x18

    void Unlink();
};

// Drops both links without recursing: walks each chain from its own link, clearing every node's links as it goes,
// so that each node is released with nothing left hanging from it.
// 0x000000014078AF50
void Node_14078AF50::Unlink()
{
    if (!tFirst && !tSecond)
        return;
    NodeRef_14078AF50 tWalk;
    tWalk.Assign(tSecond.pNode);
    tSecond.Assign(nullptr);
    while (tWalk)
    {
        NodeRef_14078AF50& rNext = tWalk->tSecond;
        NodeRef_14078AF50 tNext(rNext);
        tWalk->tFirst.Assign(nullptr);
        rNext.Assign(nullptr);
        tWalk.Assign(tNext.pNode);
    }
    tWalk.Assign(tFirst.pNode);
    tFirst.Assign(nullptr);
    while (tWalk)
    {
        NodeRef_14078AF50& rNext = tWalk->tFirst;
        NodeRef_14078AF50 tNext(rNext);
        rNext.Assign(nullptr);
        tWalk->tSecond.Assign(nullptr);
        tWalk.Assign(tNext.pNode);
    }
}
