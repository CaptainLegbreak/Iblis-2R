// iblis: std:c++17
// Checks that the object's halves line up with two inputs of the same nonzero count, then builds a scratch buffer from it and fills it from the inputs.

struct Input_140FC3390
{
    char unk0x00[0x08];
    unsigned int nCount;          // 0x08
};

struct Scratch_140FC3390
{
    void* pData = nullptr;        // 0x00
    char aUnk08[0x08];            // 0x08
    void* pBegin = nullptr;       // 0x10
    void* pEnd = nullptr;         // 0x18
    void* pCapacity = nullptr;    // 0x20
    char aUnk28[0x10];            // 0x28
};

class Object_140FC3390
{
public:
    virtual void Slot0();
    virtual int GetKind();

    bool sub_0000000140FC3390(Input_140FC3390* pFirst, Input_140FC3390* pSecond);

    char unk0x08[0x18];
    unsigned int nHalf;           // 0x20
    char unk0x24[0x0C];
    unsigned int nWidth;          // 0x30
    char unk0x34[0x0C];
    unsigned int nHeight;         // 0x40
};

void sub_0000000140FC9E70(Object_140FC3390* pObject, Scratch_140FC3390* pScratch);   // 0x0000000140FC9E70
void sub_0000000140FC66E0(Scratch_140FC3390* pScratch, Input_140FC3390* pSecond, Input_140FC3390* pFirst);   // 0x0000000140FC66E0

// 0x0000000140FC3390
bool Object_140FC3390::sub_0000000140FC3390(Input_140FC3390* pFirst, Input_140FC3390* pSecond)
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
    Scratch_140FC3390 tScratch;
    sub_0000000140FC9E70(this, &tScratch);
    sub_0000000140FC66E0(&tScratch, pSecond, pFirst);
    return true;
}
