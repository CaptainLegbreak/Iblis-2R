struct Point_1406BE120
{
    int nX;
    int nY;
};

struct Rect_1406BE120
{
    Point_1406BE120 tPos;                   // 0x00
    Point_1406BE120 tSize;                  // 0x08

    Rect_1406BE120() {}
};

class Widget_1406BE120
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14();
    virtual Rect_1406BE120 GetRect(Point_1406BE120 tOffset);   // +0x78

    bool Contains(Point_1406BE120 tPoint);
};

// 0x00000001406BE120
bool Widget_1406BE120::Contains(Point_1406BE120 tPoint)
{
    const Rect_1406BE120& tRect = GetRect(Point_1406BE120{});
    if (tPoint.nX < tRect.tPos.nX || tPoint.nY < tRect.tPos.nY || tPoint.nX >= tRect.tPos.nX + tRect.tSize.nX || tPoint.nY >= tRect.tPos.nY + tRect.tSize.nY)
    {
        return false;
    }
    return true;
}
