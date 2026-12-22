struct POINT_140BB6AB0 { int x; int y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(POINT_140BB6AB0* pPoint);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(void* hWnd, POINT_140BB6AB0* pPoint);
void sub_0000000140BB57A0(void* hWnd, unsigned int nFlags, unsigned long long nButtons, long long x, long long y);   // 0x0000000140BB57A0
// iblis: differs this caller sign-extends the point to 64 bits and passes the flags on as they came

// 0x0000000140BB6AB0
int sub_0000000140BB6AB0(void* hWnd, unsigned int nMessage, unsigned int nButtons, unsigned int nFlags)
{
    POINT_140BB6AB0 point;
    GetCursorPos(&point);
    ScreenToClient(hWnd, &point);
    sub_0000000140BB57A0(hWnd, nFlags, nButtons, point.x, point.y);
    if (nMessage == 0x20B || nMessage == 0x20C || nMessage == 0xAB || nMessage == 0xAC)
        return 1;
    return 0;
}
