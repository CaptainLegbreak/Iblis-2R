// Checks that a three-channel image's layout fits two equally sized buffers (at least two rows, row and plane sizes
// that are whole multiples of three, the second plane twice the first or absent), then reads the image into a local
// frame and writes the frame out from the second buffer into the first. Returns whether it did.
struct Buffer_140FC3450
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct alignas(16) Frame_140FC3450
{
    void* pData;                            // 0x00
    unsigned int aSize[2];                  // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned int aExtra[6];                 // 0x28

    Frame_140FC3450() : pData(nullptr), p10(nullptr), p18(nullptr), p20(nullptr) {}
};

struct Stream_140FC9F60;
struct View_140FC9F60;
void sub_0000000140FC9F60(const Stream_140FC9F60* pStream, View_140FC9F60* pView);   // 0x0000000140FC9F60
void sub_0000000140FC75D0(Frame_140FC3450* pFrame, const Buffer_140FC3450* pSource, const Buffer_140FC3450* pTarget);   // 0x0000000140FC75D0

struct Stream_140FC9F60
{
    virtual void Slot0();
    virtual unsigned int GetChannels();     // 0x08

    char a08[0x18];
    unsigned int nRows;                     // 0x20
    char a24[0x0C];
    unsigned int nRowBytes;                 // 0x30
    char a34[0x0C];
    unsigned int nPlaneBytes;               // 0x40

    bool Convert(const Buffer_140FC3450* pTarget, const Buffer_140FC3450* pSource);
};

// 0x0000000140FC3450
bool Stream_140FC9F60::Convert(const Buffer_140FC3450* pTarget, const Buffer_140FC3450* pSource)
{
    if (nRows < 2)
        return false;
    if (pTarget->nSize != pSource->nSize || !pTarget->nSize)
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
    Frame_140FC3450 tFrame;
    sub_0000000140FC9F60((const Stream_140FC9F60*)this, (View_140FC9F60*)&tFrame);
    sub_0000000140FC75D0(&tFrame, pSource, pTarget);
    return true;
}
