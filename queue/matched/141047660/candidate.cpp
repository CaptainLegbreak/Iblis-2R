// iblis: std:c++17
// Checks that the object's halves line up with two inputs of the same nonzero count, then builds a scratch buffer from it and fills it from the inputs.

struct Input_141047660
{
    char unk0x00[0x08];
    unsigned int nCount;          // 0x08
};

struct Scratch_141047660
{
    void* pData = nullptr;        // 0x00
    char aUnk08[0x08];            // 0x08
    void* pBegin = nullptr;       // 0x10
    void* pEnd = nullptr;         // 0x18
    void* pCapacity = nullptr;    // 0x20
    char aUnk28[0x10];            // 0x28
};

class Object_141047660
{
public:
    virtual void Slot0();
    virtual int GetKind();

    bool sub_0000000141047660(Input_141047660* pFirst, Input_141047660* pSecond);

    char unk0x08[0x18];
    unsigned int nHalf;           // 0x20
    char unk0x24[0x0C];
    unsigned int nWidth;          // 0x30
    char unk0x34[0x0C];
    unsigned int nHeight;         // 0x40
};

void sub_000000014104E140(Object_141047660* pObject, Scratch_141047660* pScratch);   // 0x000000014104E140
void sub_000000014104A9B0(Scratch_141047660* pScratch, Input_141047660* pSecond, Input_141047660* pFirst);   // 0x000000014104A9B0

// 0x0000000141047660
bool Object_141047660::sub_0000000141047660(Input_141047660* pFirst, Input_141047660* pSecond)
{
    if (nHalf < 2 || pFirst->nCount != pSecond->nCount || pFirst->nCount == 0 || GetKind() != 2)
        return false;
    const unsigned int nHalfWidth = nWidth >> 1;
    const unsigned int nHalfHeight = nHeight >> 1;
    if (nHalf != nHalfWidth)
        return false;
    if (nHalfHeight != 0 && nHalfHeight != nHalfWidth * 2)
        return false;
    if (nHalfWidth * 2 != nWidth || nHalfHeight * 2 != nHeight)
        return false;
    Scratch_141047660 tScratch;
    sub_000000014104E140(this, &tScratch);
    sub_000000014104A9B0(&tScratch, pSecond, pFirst);
    return true;
}
