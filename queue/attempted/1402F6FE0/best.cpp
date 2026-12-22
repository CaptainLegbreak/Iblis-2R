struct Rect_1402F6FE0
{
    int x;
    int y;
    int w;
    int h;
};

struct RectList_1402F6FE0
{
    int nUnk0;
    int nUnk4;
    Rect_1402F6FE0 rects[1];
};

struct Slot_1402F6FE0
{
    int nSkip;
    char pad4[20];
};

extern Slot_1402F6FE0 g_0000000141642A9C[];   // 0x0000000141642A9C

inline bool Overlaps_1402F6FE0(const Rect_1402F6FE0& a, const Rect_1402F6FE0& b)
{
    int dx = a.x < b.x ? b.x - a.w - a.x : a.x - b.w - b.x;
    int dy = a.y < b.y ? b.y - a.h - a.y : a.y - b.h - b.y;
    return dx < 0 && dy < 0;
}

// Returns 0 when rectangle n overlaps any earlier rectangle (except the one its slot says to skip), or when the first
// rectangle, grown 200 upward and downward, overlaps it; otherwise 1.
// 0x00000001402F6FE0
int sub_00000001402F6FE0(RectList_1402F6FE0* pList, int n)
{
    int i = 0;
    for (__int64 j = 0; j < n; ++i, ++j)
    {
        if (j != g_0000000141642A9C[n].nSkip && Overlaps_1402F6FE0(pList->rects[n], pList->rects[j]))
            return 0;
    }
    int nResult = 1;
    if (n != 0)
    {
        Rect_1402F6FE0& first = pList->rects[0];
        int h = first.h;
        int y = first.y;
        first.h += 200;
        first.y -= 200;
        if (Overlaps_1402F6FE0(first, pList->rects[i]))
            nResult = 0;
        first.h = h;
        first.y = y;
    }
    return nResult;
}
