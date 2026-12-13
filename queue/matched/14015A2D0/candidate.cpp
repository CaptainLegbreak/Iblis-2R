extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

extern char g_00000001419E95F0[];   // 0x00000001419E95F0
extern char g_00000001419E8F90[];   // 0x00000001419E8F90
extern char g_00000001419E8430[];   // 0x00000001419E8430
extern char g_00000001419E7EA0[];   // 0x00000001419E7EA0
bool sub_000000014015A330();   // 0x000000014015A330
void sub_00000001401590D0();   // 0x00000001401590D0

// 0x000000014015A2D0
void sub_000000014015A2D0(int nMode)
{
    const char* pSource;
    switch (nMode)
    {
    case 0:
        pSource = g_00000001419E8430;
        break;
    case 1:
        pSource = g_00000001419E7EA0;
        break;
    case 2:
        pSource = sub_000000014015A330() ? g_00000001419E8F90 : g_00000001419E8430;
        break;
    default:
        pSource = g_00000001419E8430;
        break;
    }
    memcpy(g_00000001419E95F0, pSource, 0x564);
    sub_00000001401590D0();
}
