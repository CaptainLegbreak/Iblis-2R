struct HWND__;
typedef HWND__* HWND;
struct POINT
{
    long x;
    long y;
};
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(HWND hWnd, POINT* lpPoint);
extern "C" long __cdecl lroundf(float x);

struct Vec2_140B3C3D0
{
    float fX;
    float fY;
};

struct Vec2i_140B3C3D0
{
    int nX;
    int nY;

    Vec2i_140B3C3D0(int x, int y) : nX(x), nY(y) {}
};

// The size of a box at the screen origin, measured in the window's client coordinates.
// 0x0000000140B3C3D0
Vec2i_140B3C3D0* sub_0000000140B3C3D0(HWND hWnd, Vec2i_140B3C3D0* pResult, Vec2_140B3C3D0 tSize)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pResult]() mutable -> Vec2i_140B3C3D0*
    {
        auto& pResult2 = pResult;
        float fLeft = 0.0f;
        float fTop = 0.0f;
        POINT tMin = { lroundf(fLeft), lroundf(fTop) };
        POINT tMax = { lroundf(tSize.fX + fLeft), lroundf(tSize.fY + fTop) };
        ScreenToClient(hWnd, &tMin);
        ScreenToClient(hWnd, &tMax);
        *pResult2 = Vec2i_140B3C3D0(tMax.x - tMin.x, tMax.y - tMin.y);
        return pResult2;
    }();
}
