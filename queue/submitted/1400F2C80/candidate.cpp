// Slows a pointer that is close to its rest position: a move under the limit is scaled up, and one that comes too soon after the
// last is dropped. Returns whether the move counts.
#include <stdlib.h>

// Reads the value once; the compiler may not move other reads across it.
// non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
template<class T> __forceinline T ReadOnce(const T& r) { const T n = r; for (int nOnce = 1; nOnce; --nOnce) {} return n; }
template<class T> __forceinline T Snapshot(const T& v) { T r = v; const T& q = r; return q; }
struct Widget_1400F2C80
{
    char unk0x00[2];
    unsigned short nX;                      // 0x02
    char unk0x04[2];
    unsigned short nY;                      // 0x06
    char unk0x08[8];
    int nLongX;                             // 0x10
    int nLongY;                             // 0x14
};
struct Event_1400F2C80
{
    int nType;                              // 0x00
    char unk0x04[8];
    int nState;                             // 0x0C
    char unk0x10[0x28];
    Widget_1400F2C80* pWidget;              // 0x38
};
struct Pointer_1400F2C80
{
    unsigned int nFlags;                    // 0x00
    char unk0x04[0x14];
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
};
struct Settings_077F30
{
    char unk0x00[8];
    int nTime;                               // 0x08
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern unsigned int g_0000000141F6851C;   // 0x0000000141F6851C

static __forceinline int GetX(const Event_1400F2C80* pEvent)
{
    switch (pEvent->nType)
    {
    case 2:
    case 4:
    case 5:
        return pEvent->pWidget->nLongX;
    default:
        { if (pEvent->pWidget) return pEvent->pWidget->nX; return 0; }
    }
}
static __forceinline int GetY(const Event_1400F2C80* pEvent)
{
    switch (pEvent->nType)
    {
    case 2:
    case 4:
    case 5:
        return pEvent->pWidget->nLongY;
    default:
        return pEvent->pWidget ? pEvent->pWidget->nY : 0;
    }
}
static __forceinline unsigned int Distance(int nX, int nY)
{
    if (nX >= nY)
        return (unsigned int)(nX * 983 + nY * 407) >> 10;
    return (unsigned int)(nY * 983 + nX * 407) >> 10;
}

// 0x00000001400F2C80
int sub_00000001400F2C80(const Event_1400F2C80* pEvent, Pointer_1400F2C80* pPointer, long long u2_, long long u3_)
{ long long k_u3_ = u3_;
    int& nX = *(int*)&u3_; nX = GetX(pEvent);
    int& nY = *(int*)&u2_; nY = GetY(pEvent);
    int nMoveX = pPointer->nX - nX;
    int nMoveY = pPointer->nY - nY;
    const int nAbsX = abs(nMoveX);
    if (nAbsX >= 0x100)
        return 0;
    int& nAbsY = *(int*)&k_u3_; nAbsY = abs(nMoveY);
    if (nAbsY >= 0x100)
        return 0;
    if (nAbsX < 1 && nAbsY < 1)
        return 0;
    const unsigned int nRaw = Distance(nAbsX, nAbsY);
    const unsigned int nDistance = nRaw > 1 ? nRaw : 1;
    unsigned int const& nFlags = pPointer->nFlags;
    unsigned int nLimit = 3;
    bool bScale = true;
    if ((nFlags & 0x44) == 0x44)
        nLimit = 5;
    else if (nFlags & 8)
        nLimit = (nFlags & 0x40) ? 5 : 4;
    else if (nFlags & 0x10)
        bScale = false;
    if (bScale && nDistance < nLimit)
    {
        const float fScale = (float)(int)nLimit / (float)(int)nDistance;
        nMoveX = (int)((float)nMoveX * fScale);
        nMoveY = (int)((float)nMoveY * fScale);
    }
    pPointer->nX = nX + nMoveX;
    pPointer->nY = nY + nMoveY;
    const unsigned int nNow = Snapshot(g_0000000141E11688->nTime);
    if (pEvent->nType == 0 && (nFlags & 8))
    {
        switch (ReadOnce(pEvent->nState))
        {
        case 2:
        case 3:
        case 6:
            if (nNow - g_0000000141F6851C < 0x118)
                return 0;
            break;
        }
    }
    g_0000000141F6851C = nNow;
    return 1;
}
