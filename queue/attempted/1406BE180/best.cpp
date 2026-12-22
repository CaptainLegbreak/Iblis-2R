struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140D096B0(Widget*, Point*); // 0x140667CC0
struct sub_0000000140189160_Node;
float sub_0000000140189160(sub_0000000140189160_Node* pNode);   // 0x0000000140189160

struct Rect_1406BE180 { int nX, nY, nWidth, nHeight; };

struct Widget_1406BE180
{
    char pad00[0x30];
    sub_0000000140189160_Node* pScaleNode;  // 0x30
    char pad38[0x48];
    float fScale;                           // 0x80
    char pad84[0x578 - 0x84];
    Rect_1406BE180 tHitRect;                // 0x578

    Rect_1406BE180* sub_00000001406BE180(Rect_1406BE180* pOut);
};

// The widget's hit rectangle in physical pixels: the stored rectangle scaled by the node and widget scales, offset
// by the widget's physical position.
// 0x00000001406BE180
Rect_1406BE180* Widget_1406BE180::sub_00000001406BE180(Rect_1406BE180* pOut)
{
    float fNodeScale = pScaleNode ? sub_0000000140189160(pScaleNode) : 1.0f;
    float fTotal = fNodeScale * fScale;
    int nX = (int)((float)tHitRect.nX * fTotal);
    int nY = (int)((float)tHitRect.nY * fTotal);
    int nWidth = (int)((float)tHitRect.nWidth * fTotal);
    int nHeight = (int)((float)tHitRect.nHeight * fTotal);
    Point tPosition;
    Point* pPosition = PositionPhysical_140D096B0((Widget*)this, &tPosition);
    pOut->nWidth = nWidth;
    pOut->nHeight = nHeight;
    pOut->nX = pPosition->x + nX;
    pOut->nY = pPosition->y + nY;
    return pOut;
}
