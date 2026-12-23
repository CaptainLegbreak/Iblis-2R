// Checks that a four-channel image's layout fits two equally sized buffers (at least two rows, row and plane sizes
// that are whole multiples of four, the second plane twice the first or absent), then reads the image into a local
// frame and writes the frame out from the second buffer into the first. Returns whether it did.
struct Buffer_141047800
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct alignas(16) Frame_141047800
{
    void* pData;                            // 0x00
    unsigned int aSize[2];                  // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned int aExtra[10];                // 0x28

    Frame_141047800() : pData(nullptr), p10(nullptr), p18(nullptr), p20(nullptr) {}
};

struct Stream_14104E340;
struct View_14104E340;
void sub_000000014104E340(const Stream_14104E340* pStream, View_14104E340* pView);   // 0x000000014104E340
void sub_000000014104CCA0(Frame_141047800* pFrame, const Buffer_141047800* pSource, const Buffer_141047800* pTarget);   // 0x000000014104CCA0

struct Stream_14104E340
{
    virtual void Slot0();
    virtual unsigned int GetChannels();     // 0x08

    char a08[0x18];
    unsigned int nRows;                     // 0x20
    char a24[0x0C];
    unsigned int nRowBytes;                 // 0x30
    char a34[0x0C];
    unsigned int nPlaneBytes;               // 0x40

    bool Convert(const Buffer_141047800* pTarget, const Buffer_141047800* pSource);
};

// 0x0000000141047800
bool Stream_14104E340::Convert(const Buffer_141047800* pTarget, const Buffer_141047800* pSource)
{
    if (nRows < 2)
        return false;
    if (pTarget->nSize != pSource->nSize || !pTarget->nSize)
        return false;
    if (GetChannels() != 4)
        return false;
    const unsigned int nRowQuarter = nRowBytes / 4;
    const unsigned int nPlaneQuarter = nPlaneBytes / 4;
    if (nRows != nRowQuarter)
        return false;
    if (nPlaneQuarter && nPlaneQuarter != nRowQuarter * 2)
        return false;
    if (nRowQuarter * 4 != nRowBytes)
        return false;
    if (nPlaneQuarter * 4 != nPlaneBytes)
        return false;
    Frame_141047800 tFrame;
    sub_000000014104E340((const Stream_14104E340*)this, (View_14104E340*)&tFrame);
    sub_000000014104CCA0(&tFrame, pSource, pTarget);
    return true;
}
