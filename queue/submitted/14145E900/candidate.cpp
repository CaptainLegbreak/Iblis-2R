struct Tree_140510DA0;
Tree_140510DA0* sub_000000014145F540(Tree_140510DA0* pThis, const Tree_140510DA0* pOther);   // 0x000000014145F540
void sub_00000001414514C0(void* pList, void* pHead);   // 0x00000001414514C0
struct Node;
Node* sub_000000014145F5E0(void* pContext, const Node* pSource, Node* pParent);   // 0x000000014145F5E0
struct Link_14145E900
{
    Link_14145E900* pParent;                    // 0x00
    Link_14145E900* pLeft;                      // 0x08
    Link_14145E900* pRight;                     // 0x10
};
// A tree whose header doubles as the end node.
struct Tree_14145E900
{
    Link_14145E900* pRoot;                      // 0x00
    void* pFirst;                               // 0x08
    void* pLast;                                // 0x10
    bool bBlack;                                // 0x18
    unsigned long long nSize;                   // 0x20

    __forceinline Tree_14145E900(const Tree_14145E900& t) : pRoot(nullptr), pFirst(this), pLast(this), bBlack(false), nSize(0)
    {
        
        if (this != &t)
        {
            Clear();
            if (t.pRoot)
            {
                pRoot = reinterpret_cast<Link_14145E900*>(sub_000000014145F5E0(this, reinterpret_cast<const Node*>(t.pRoot), reinterpret_cast<Node*>(this)));
                pFirst = Minimum(pRoot);
                pLast = Maximum(pRoot);
                nSize = t.nSize;
            }
        }
    }
    __forceinline void Clear()
    {
        sub_00000001414514C0(this, pRoot);
        pRoot = nullptr;
        pFirst = this;
        pLast = this;
        nSize = 0;
    }
    static __forceinline Link_14145E900* Minimum(Link_14145E900* p)
    {
        while (p->pLeft)
            p = p->pLeft;
        return p;
    }
    static __forceinline Link_14145E900* Maximum(Link_14145E900* p)
    {
        while (p->pRight)
            p = p->pRight;
        return p;
    }
};
// The same tree with other nodes, copied by a function of its own.
struct TreeCopy_14145E900
{
    char a00[0x28];

    __forceinline TreeCopy_14145E900(const TreeCopy_14145E900& t) { sub_000000014145F540(reinterpret_cast<Tree_140510DA0*>(this), reinterpret_cast<const Tree_140510DA0*>(&t)); }
};
extern const char g_0000000141730C28[];   // 0x0000000141730C28

struct Sets_14145E900
{
    const void* pVtbl;                          // 0x00
    void* pOwner;                               // 0x08
    void* p10;                                  // 0x10
    Tree_14145E900 t18;                         // 0x18
    void* p40;                                 // 0x40
    void* p48;                                 // 0x48
    void* p50;                                 // 0x50
    void* p58;                                 // 0x58
    void* p60;                                 // 0x60
    void* p68;                                 // 0x68
    void* p70;                                 // 0x70
    void* p78;                                 // 0x78
    void* p80;                                 // 0x80
    void* p88;                                 // 0x88
    void* p90;                                 // 0x90
    void* p98;                                 // 0x98
    void* pA0;                                 // 0xa0
    void* pA8;                                 // 0xa8
    void* pB0;                                 // 0xb0
    void* pB8;                                 // 0xb8
    TreeCopy_14145E900 tC0;                     // 0xc0
    void* pE8;                                 // 0xe8
    void* pF0;                                 // 0xf0
    void* pF8;                                 // 0xf8
    void* p100;                                // 0x100
    void* p108;                                // 0x108
    TreeCopy_14145E900 t110;                    // 0x110
    void* p138;                                // 0x138
    void* p140;                                // 0x140
    void* p148;                                // 0x148
    void* p150;                                // 0x150
    void* p158;                                // 0x158
    TreeCopy_14145E900 t160;                    // 0x160
    void* p188;                                // 0x188
    void* p190;                                // 0x190
    void* p198;                                // 0x198
    void* p1A0;                                // 0x1a0
    void* p1A8;                                // 0x1a8
    TreeCopy_14145E900 t1B0;                    // 0x1b0
    void* p1D8;                                // 0x1d8
    void* p1E0;                                // 0x1e0

    Sets_14145E900(const Sets_14145E900& t);
};
static_assert(sizeof(Sets_14145E900) == 0x1e8, "size");

// The copy constructor.
// 0x000000014145E900
Sets_14145E900::Sets_14145E900(const Sets_14145E900& t)
    : pVtbl(g_0000000141730C28), pOwner(t.pOwner), p10(t.p10), t18(t.t18),
      p40(t.p40), p48(t.p48), p50(t.p50), p58(t.p58), p60(t.p60), p68(t.p68), p70(t.p70), p78(t.p78),
      p80(t.p80), p88(t.p88), p90(t.p90), p98(t.p98), pA0(t.pA0), pA8(t.pA8), pB0(t.pB0), pB8(t.pB8),
      tC0(t.tC0), pE8(t.pE8), pF0(t.pF0), pF8(t.pF8), p100(t.p100), p108(t.p108),
      t110(t.t110), p138(t.p138), p140(t.p140), p148(t.p148), p150(t.p150), p158(t.p158),
      t160(t.t160), p188(t.p188), p190(t.p190), p198(t.p198), p1A0(t.p1A0), p1A8(t.p1A8),
      t1B0(t.t1B0), p1D8(t.p1D8), p1E0(t.p1E0)
{
}
