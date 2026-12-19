struct Vec2_140FC6D00
{
    float x;
    float y;

    Vec2_140FC6D00() {}
    Vec2_140FC6D00(float x_, float y_) : x(x_), y(y_) {}
};

Vec2_140FC6D00 sub_0000000140FC6D00(const Vec2_140FC6D00& tValue, const Vec2_140FC6D00& tMinimum);   // 0x0000000140FC6D00
void sub_0000000140805980(unsigned long long* begin, unsigned long long value, unsigned int count);   // 0x0000000140805980

extern Vec2_140FC6D00 g_0000000141D382F0;   // 0x0000000141D382F0

struct Size_140FBF760
{
    char _unk0x00[0x60];
    unsigned int nWidth;    // 0x60
    unsigned int nHeight;   // 0x64
};

struct Fill_140FBF760
{
    unsigned long long* pData;   // 0x00
    unsigned int nCount;         // 0x08
    int nStride;                 // 0x0C
};

// 0x0000000140FBF760
bool sub_0000000140FBF760(Size_140FBF760* pSize, Fill_140FBF760* pFill)
{
    if (pFill->pData == nullptr || pFill->nCount == 0 || pFill->nStride != 8)
        return false;

    Vec2_140FC6D00 aSize[1] = { Vec2_140FC6D00((float)pSize->nWidth, (float)pSize->nHeight) };
    Vec2_140FC6D00 tValue = sub_0000000140FC6D00(aSize[0], g_0000000141D382F0);
    sub_0000000140805980(pFill->pData, *(unsigned long long*)&tValue, pFill->nCount);
    return true;
}
