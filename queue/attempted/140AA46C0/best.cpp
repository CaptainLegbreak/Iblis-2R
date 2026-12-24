#include <windows.h>
#include <intrin.h>
struct Rect_140AA46C0
{
    int nLeft, nTop, nRight, nBottom;
    bool operator==(const Rect_140AA46C0& o) const
    {
        return nLeft == o.nLeft && nTop == o.nTop && nRight == o.nRight && nBottom == o.nBottom;
    }
    bool operator!=(const Rect_140AA46C0& o) const { return !(*this == o); }
    Rect_140AA46C0& operator=(const Rect_140AA46C0& o)
    {
        nLeft = o.nLeft;
        nTop = o.nTop;
        nRight = o.nRight;
        nBottom = o.nBottom;
        return *this;
    }
};
struct Shared_140AA3D00
{
    char unk0x00[0x10];
    SRWLOCK tLock;          // 0x10
    char unk0x18[8];
    volatile long nRefs;    // 0x20
};
void sub_0000000140AA3D00(Shared_140AA3D00* pShared); // 0x140AA3D00
Shared_140AA3D00* sub_0000000140AA21A0(void* pKey); // 0x140AA21A0

struct SharedRef_140AA46C0
{
    Shared_140AA3D00* p;
    explicit SharedRef_140AA46C0(Shared_140AA3D00* q) : p(q) {}
    ~SharedRef_140AA46C0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 0)
            sub_0000000140AA3D00(p);
    }
};
struct SharedLock_140AA46C0
{
    Shared_140AA3D00* p;
    SRWLOCK* pLock;
    explicit SharedLock_140AA46C0(Shared_140AA3D00* q) : p(q), pLock(&q->tLock)
    {
        if (p)
            AcquireSRWLockExclusive(pLock);
    }
    ~SharedLock_140AA46C0()
    {
        if (p)
            ReleaseSRWLockExclusive(pLock);
    }
};

struct Target_140AA46C0 { char unk0x00[0x24]; Rect_140AA46C0 tRect; };
struct Window_140AA46C0
{
    char unk0x00[0x1C];
    char tSource[0x114];                // 0x1C
    void* pKey;                         // 0x130
    char unk0x138[0x24];
    Rect_140AA46C0 tRect;               // 0x15C
    char unk0x16C[4];
    Target_140AA46C0* pTarget;          // 0x170
    char unk0x178[0x44];
    int nState;                         // 0x1BC
    char unk0x1C0[0x58];
    Rect_140AA46C0 tExpected;           // 0x218
};
extern int g_0000000141CFBE84; // 0x141CFBE84
extern Rect_140AA46C0 g_0000000141D644E0; // 0x141D644E0
int sub_0000000140B58AC0(int nKind, void* pFirst, void* pUnused, void* pSecond);   // 0x0000000140B58AC0

// 0x140AA46C0
void sub_0000000140AA46C0(Window_140AA46C0* pWindow)
{
    if (pWindow->tRect != pWindow->tExpected) {
        sub_0000000140B58AC0(0x85100083, pWindow->tSource, nullptr, nullptr);
    }
    if (g_0000000141CFBE84 != 2) {
        SharedRef_140AA46C0 tShared(sub_0000000140AA21A0(pWindow->pKey));
        {
            SharedLock_140AA46C0 tLock(tShared.p);
            pWindow->pTarget->tRect = g_0000000141D644E0;
        }
    }
    pWindow->nState = 4;
}
