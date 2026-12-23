// Checks that a three-channel image's layout fits three equally sized buffers (at least two rows, row and plane sizes
// that are whole multiples of three, the second plane twice the first or absent), then reads the image into a local
// frame and writes the frame out from the two sources into the target. Returns whether it did.
struct Buffer_141047400
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct alignas(16) Frame_141047400
{
    void* pData;                            // 0x00
    unsigned int aSize[2];                  // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned int aExtra[6];                 // 0x28

    Frame_141047400() : pData(nullptr), p10(nullptr), p18(nullptr), p20(nullptr) {}
};

struct Stream_14104E230;
struct View_14104E230;
void sub_000000014104E230(const Stream_14104E230* pStream, View_14104E230* pView);   // 0x000000014104E230
void sub_000000014104BE50(Frame_141047400* pFrame, const Buffer_141047400* pTarget, const Buffer_141047400* pFirst, const Buffer_141047400* pSecond);   // 0x000000014104BE50

struct Stream_14104E230
{
    virtual void Slot0();
    virtual unsigned int GetChannels();     // 0x08

    char a08[0x18];
    unsigned int nRows;                     // 0x20
    char a24[0x0C];
    unsigned int nRowBytes;                 // 0x30
    char a34[0x0C];
    unsigned int nPlaneBytes;               // 0x40

    bool ConvertPair(const Buffer_141047400* pFirst, const Buffer_141047400* pSecond, const Buffer_141047400* pTarget);
};

// 0x0000000141047A80
bool Stream_14104E230::ConvertPair(const Buffer_141047400* pFirst, const Buffer_141047400* pSecond, const Buffer_141047400* pTarget)
{
    if (nRows < 2)
        return false;
    if (pFirst->nSize != pTarget->nSize || !pFirst->nSize || pSecond->nSize != pTarget->nSize || !pSecond->nSize)
        return false;
    if (GetChannels() != 3)
        return false;
    const unsigned int nRowThird = nRowBytes / 3;
    const unsigned int nPlaneThird = nPlaneBytes / 3;
    if (nRows != nRowThird)
        return false;
    if (nPlaneThird && nPlaneThird != nRowThird * 2)
        return false;
    if (nRowThird * 3 != nRowBytes)
        return false;
    if (nPlaneThird * 3 != nPlaneBytes)
        return false;
    Frame_141047400 tFrame;
    sub_000000014104E230((const Stream_14104E230*)this, (View_14104E230*)&tFrame);
    sub_000000014104BE50(&tFrame, pTarget, pFirst, pSecond);
    return true;
}
