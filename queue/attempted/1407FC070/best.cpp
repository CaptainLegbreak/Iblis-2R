#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);             // 0x000000014061D0E0

struct Node_1407FC070;

// A counted reference to a node.
struct NodeRef_1407FC070
{
    Node_1407FC070* pNode;

    NodeRef_1407FC070() : pNode(nullptr) {}
    NodeRef_1407FC070(const NodeRef_1407FC070& t) : pNode(t.pNode)
    {
        if (pNode)
            _InterlockedIncrement(&((Shared_0000000140614050*)pNode)->nRefs);
    }
    ~NodeRef_1407FC070()
    {
        Shared_0000000140614050* p = (Shared_0000000140614050*)pNode;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    void Assign(Node_1407FC070* p) { sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)p); }
    Node_1407FC070* operator->() const { return pNode; }
    explicit operator bool() const { return pNode != nullptr; }
};

struct Node_1407FC070
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    NodeRef_1407FC070 tFirst;               // 0x10
    NodeRef_1407FC070 tSecond;              // 0x18

    void Unlink();
};

// Drops both links without recursing: walks each chain from its own link, clearing every node's links as it goes,
// so that each node is released with nothing left hanging from it.
// 0x00000001407FC070
void Node_1407FC070::Unlink()
{
    if (!tFirst && !tSecond)
        return;
    NodeRef_1407FC070 tWalk;
    tWalk.Assign(tSecond.pNode);
    tSecond.Assign(nullptr);
    while (tWalk)
    {
        NodeRef_1407FC070& rNext = tWalk->tSecond;
        NodeRef_1407FC070 tNext(rNext);
        tWalk->tFirst.Assign(nullptr);
        rNext.Assign(nullptr);
        tWalk.Assign(tNext.pNode);
    }
    tWalk.Assign(tFirst.pNode);
    tFirst.Assign(nullptr);
    while (tWalk)
    {
        NodeRef_1407FC070& rNext = tWalk->tFirst;
        NodeRef_1407FC070 tNext(rNext);
        rNext.Assign(nullptr);
        tWalk->tSecond.Assign(nullptr);
        tWalk.Assign(tNext.pNode);
    }
}
