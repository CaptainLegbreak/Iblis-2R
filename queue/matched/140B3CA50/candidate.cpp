struct POINT_140B3CA50 { int x; int y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(POINT_140B3CA50* pPoint);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(void* hWnd, POINT_140B3CA50* pPoint);
void sub_0000000140B3B830(void* hWnd, unsigned int nFlags, unsigned long long nButtons, long long x, long long y);   // 0x0000000140B3B830
// iblis: differs this caller sign-extends the point to 64 bits and passes the flags on as they came

// 0x0000000140B3CA50
int sub_0000000140B3CA50(void* hWnd, unsigned int nMessage, unsigned int nButtons, unsigned int nFlags)
{
    POINT_140B3CA50 point;
    GetCursorPos(&point);
    ScreenToClient(hWnd, &point);
    sub_0000000140B3B830(hWnd, nFlags, nButtons, point.x, point.y);
    if (nMessage == 0x20B || nMessage == 0x20C || nMessage == 0xAB || nMessage == 0xAC)
        return 1;
    return 0;
}
