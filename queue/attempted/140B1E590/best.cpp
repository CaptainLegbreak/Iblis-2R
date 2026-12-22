#include <windows.h>
#include <intrin.h>
struct Rect_140B1E590
{
    int nLeft, nTop, nRight, nBottom;
    bool operator==(const Rect_140B1E590& o) const
    {
        return nLeft == o.nLeft && nTop == o.nTop && nRight == o.nRight && nBottom == o.nBottom;
    }
    bool operator!=(const Rect_140B1E590& o) const { return !(*this == o); }
    Rect_140B1E590& operator=(const Rect_140B1E590& o)
    {
        nLeft = o.nLeft;
        nTop = o.nTop;
        nRight = o.nRight;
        nBottom = o.nBottom;
        return *this;
    }
};
struct Shared_140B1DBD0
{
    char unk0x00[0x10];
    SRWLOCK tLock;          // 0x10
    char unk0x18[8];
    volatile long nRefs;    // 0x20
};
void sub_0000000140B1DBD0(Shared_140B1DBD0* pShared); // 0x140B1DBD0
Shared_140B1DBD0* sub_0000000140B1C070(void* pKey); // 0x140B1C070

struct SharedRef_140B1E590
{
    Shared_140B1DBD0* p;
    explicit SharedRef_140B1E590(Shared_140B1DBD0* q) : p(q) {}
    ~SharedRef_140B1E590()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 0)
            sub_0000000140B1DBD0(p);
    }
};
struct SharedLock_140B1E590
{
    Shared_140B1DBD0* p;
    SRWLOCK* pLock;
    explicit SharedLock_140B1E590(Shared_140B1DBD0* q) : p(q), pLock(&q->tLock)
    {
        if (p)
            AcquireSRWLockExclusive(pLock);
    }
    ~SharedLock_140B1E590()
    {
        if (p)
            ReleaseSRWLockExclusive(pLock);
    }
};

struct Target_140B1E590 { char unk0x00[0x24]; Rect_140B1E590 tRect; };
struct Window_140B1E590
{
    char unk0x00[0x1C];
    char tSource[0x114];                // 0x1C
    void* pKey;                         // 0x130
    char unk0x138[0x24];
    Rect_140B1E590 tRect;               // 0x15C
    char unk0x16C[4];
    Target_140B1E590* pTarget;          // 0x170
    char unk0x178[0x44];
    int nState;                         // 0x1BC
    char unk0x1C0[0x58];
    Rect_140B1E590 tExpected;           // 0x218
};
extern int g_0000000141DEB0B0; // 0x141DEB0B0
extern Rect_140B1E590 g_0000000141E53890; // 0x141E53890
int sub_0000000140BD36B0(int nKind, void* pFirst, void* pUnused, void* pSecond);   // 0x0000000140BD36B0

// 0x140B1E590
void sub_0000000140B1E590(Window_140B1E590* pWindow)
{
    if (pWindow->tRect != pWindow->tExpected) {
        sub_0000000140BD36B0(0x85100083, pWindow->tSource, nullptr, nullptr);
    }
    if (g_0000000141DEB0B0 != 2) {
        SharedRef_140B1E590 tShared(sub_0000000140B1C070(pWindow->pKey));
        {
            SharedLock_140B1E590 tLock(tShared.p);
            pWindow->pTarget->tRect = g_0000000141E53890;
        }
    }
    pWindow->nState = 4;
}
