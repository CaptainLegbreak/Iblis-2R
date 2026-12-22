#include <math.h>
struct Size_1402202F0
{
    int nX;     // 0x00
    int nY;     // 0x04
};
struct Rect_1402201C0
{
    Size_1402202F0 tPos;    // 0x00
    Size_1402202F0 tSize;   // 0x08
};
class Area_1402202F0
{
public:
    unsigned char pad000[0x628];
    Size_1402202F0 tEnd;    // 0x628

    Size_1402202F0 sub_0000000140223650();   // 0x0000000140223650
};
struct Node_140189160;
float sub_0000000140189160(Node_140189160* pNode);   // 0x0000000140189160
class Widget_1402201C0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual Rect_1402201C0 GetRect(Size_1402202F0 tScale, Size_1402202F0 tCell);   // +0xF0
    unsigned char pad008[0x28];
    Node_140189160* pParent;    // 0x30
    unsigned char pad038[0x48];
    float fScale;               // 0x80
    unsigned char pad084[0x534];
    int nOffsetX;               // 0x5B8
    int nOffsetY;               // 0x5BC

    Rect_1402201C0 sub_00000001402201C0(Size_1402202F0 tCell);
};

// 0x00000001402201C0
__declspec(safebuffers) Rect_1402201C0 Widget_1402201C0::sub_00000001402201C0(Size_1402202F0 tCell)
{
    Rect_1402201C0 tResult = {};
    if (tCell.nX != -1 && tCell.nY != -1) {
        Size_1402202F0 tOne;
        tOne.nX = 1;
        tOne.nY = 1;
        tResult = GetRect(tOne, tCell);
        const Size_1402202F0& tExtent = ((Area_1402202F0*)this)->sub_0000000140223650();
        float fHalfW = (float)(tExtent.nX - 1) * 0.5f;
        float fHalfH = (float)(tExtent.nY - 1) * 0.5f;
        float fWorld = (pParent ? sub_0000000140189160(pParent) : 1.0f) * fScale;
        tResult.tPos.nX += (int)roundf((float)nOffsetX * fWorld * fHalfW);
        tResult.tPos.nY += (int)roundf((float)nOffsetY * fWorld * fHalfH);
    }
    return tResult;
}
