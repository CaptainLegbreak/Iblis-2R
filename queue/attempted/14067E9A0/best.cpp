#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    char _unk0x80[0x10];
    D2UIWidgetStrc* pContent;                          // +0x90
    char _unk0x98[0x6C];
    int nDirection;                                    // +0x104

    D2UIRectStrc GetRect() const;                      // 0x0000000140667940
    D2UIRectStrc sub_0000000140667990() const;         // 0x0000000140667990
    float sub_000000014067E9A0() const;
    D2UIRectStrc GetR2() const { if (bFitToParent) return D2UIRectStrc(0, 0, 0, 0); return tRect; }
 D2UIPointStrc GetPosition() const { return GetR2().tPosition; }
 D2UIRectStrc GetR3() const { if (bFitToParent) return pParent->GetRect(); return tRect; }

};

// How far the content is scrolled, from 0 to 1.
// 0x000000014067E9A0
float D2UIWidgetStrc::sub_000000014067E9A0() const
{
    const int nDir = nDirection;
    const D2UIRectStrc tContent = pContent->sub_0000000140667990();
    D2UIRectStrc tR; new (&tR) D2UIRectStrc(GetR3()); const int nW = tR.tSize.nX; const int nH = tR.tSize.nY; _ReadWriteBarrier();
    int nPos, nRange;
    if (nDir == 1)
    {
        if (tContent.tSize.nX > nW)
        {
            nPos = -pContent->GetPosition().nX; nRange = tContent.tSize.nX - nW; goto scrolled;
        }
    }
    else
    {
        if (tContent.tSize.nY > nH)
        {
            nPos = -pContent->GetPosition().nY; nRange = tContent.tSize.nY - nH; goto scrolled;
        }
    }
    return 0.0f;
scrolled:
    return (float)nPos / (float)nRange;
}
