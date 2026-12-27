// iblis: std:c++17
struct Point_14064E970
{
    int nX = 0;
    int nY = 0;

};

struct Rect_14064E970
{
    Point_14064E970 tPos;                   // 0x00
    Point_14064E970 tSize;                  // 0x08

    Rect_14064E970() {}
    bool Contains(const Point_14064E970& tPoint) const
    {
        return tPoint.nX >= tPos.nX && tPoint.nY >= tPos.nY && tPoint.nX < tPos.nX + tSize.nX && tPoint.nY < tPos.nY + tSize.nY;
    }
};

class Widget_14064E970
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14();
    virtual Rect_14064E970 GetRect(Point_14064E970 tOffset);   // +0x78

    bool Contains(Point_14064E970 tPoint);
};

// 0x000000014064E970
bool Widget_14064E970::Contains(Point_14064E970 tPoint)
{
    return GetRect(Point_14064E970{}).Contains(tPoint);
}
