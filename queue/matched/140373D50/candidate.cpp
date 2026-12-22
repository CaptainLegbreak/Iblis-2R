struct Rect_140373D50
{
    unsigned int nX;        // 0x00
    unsigned int nY;        // 0x04
    int nWidth;             // 0x08
    int nHeight;            // 0x0C
};
struct Point_140373D50
{
    unsigned int nX;        // 0x00
    unsigned int nY;        // 0x04
};

int sub_0000000140370470(void* pRoom, Rect_140373D50* pRect, Point_140373D50* pPoint, int nWidth, int nHeight);   // 0x0000000140370470
void sub_000000014032C4B0(void* pLevel, void* pRoom, Point_140373D50* pPoint);   // 0x000000014032C4B0

// Walks every second tile inside the first 12x12 tiles of the rectangle and handles each
// free spot, at most 32 of them.
// 0x0000000140373D50
int sub_0000000140373D50(void* pLevel, void* pRoom, Rect_140373D50* pRect)
{
    int nRectWidth = pRect->nWidth;
    int nWidth = nRectWidth > 12 ? 12 : nRectWidth;
    unsigned int nEndX = pRect->nX + nWidth;
    int nRectHeight = pRect->nHeight;
    int nHeight = nRectHeight > 12 ? 12 : nRectHeight;
    unsigned int nEndY = pRect->nY + nHeight;
    int nCount = 0;
    for (unsigned int nX = pRect->nX + 1; nX < nEndX; nX += 2)
    {
        for (unsigned int nY = pRect->nY + 1; nY < nEndY; nY += 2)
        {
            Point_140373D50 tPoint;
            tPoint.nX = nX;
            tPoint.nY = nY;
            if (sub_0000000140370470(pRoom, pRect, &tPoint, 1, 1) == 1)
            {
                sub_000000014032C4B0(pLevel, pRoom, &tPoint);
                if (++nCount >= 32)
                    return 1;
            }
        }
    }
    return 1;
}
