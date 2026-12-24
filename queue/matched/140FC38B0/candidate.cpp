// Checks that a four-channel image's layout fits three equally sized buffers (at least two rows, row and plane sizes
// that are whole multiples of four, the second plane twice the first or absent), then reads the image into a local
// frame and writes the frame out from the two sources into the target. Returns whether it did.
struct Buffer_140FC3130
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct alignas(16) Frame_140FC3210
{
    void* pData;                            // 0x00
    unsigned int aSize[2];                  // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned int aExtra[10];                 // 0x28

    Frame_140FC3210() : pData(nullptr), p10(nullptr), p18(nullptr), p20(nullptr) {}
};

struct Stream_140FCA070;
struct View_140FCA070;
void sub_0000000140FCA070(const Stream_140FCA070* pStream, View_140FCA070* pView);   // 0x0000000140FCA070
void sub_0000000140FC8F20(Frame_140FC3210* pFrame, const Buffer_140FC3130* pTarget, const Buffer_140FC3130* pFirst, const Buffer_140FC3130* pSecond);   // 0x0000000140FC8F20

struct Stream_140FCA070
{
    virtual void Slot0();
    virtual unsigned int GetChannels();     // 0x08

    char a08[0x18];
    unsigned int nRows;                     // 0x20
    char a24[0x0C];
    unsigned int nRowBytes;                 // 0x30
    char a34[0x0C];
    unsigned int nPlaneBytes;               // 0x40

    bool ConvertPair(const Buffer_140FC3130* pFirst, const Buffer_140FC3130* pSecond, const Buffer_140FC3130* pTarget);
};

// 0x0000000140FC38B0
bool Stream_140FCA070::ConvertPair(const Buffer_140FC3130* pFirst, const Buffer_140FC3130* pSecond, const Buffer_140FC3130* pTarget)
{
    if (nRows < 2)
        return false;
    if (pFirst->nSize != pTarget->nSize || !pFirst->nSize || pSecond->nSize != pTarget->nSize || !pSecond->nSize)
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
    Frame_140FC3210 tFrame;
    sub_0000000140FCA070((const Stream_140FCA070*)this, (View_140FCA070*)&tFrame);
    sub_0000000140FC8F20(&tFrame, pTarget, pFirst, pSecond);
    return true;
}
