
#include <cstring>

extern char g_00000001418FA580[];   // 0x00000001418FA580
extern char g_00000001418F9F30[];   // 0x00000001418F9F30
extern char g_00000001418F93D0[];   // 0x00000001418F93D0
extern char g_00000001418F8E40[];   // 0x00000001418F8E40
bool sub_000000014012F310();   // 0x000000014012F310
void sub_000000014012E0B0();   // 0x000000014012E0B0

// 0x000000014012F2B0
void sub_000000014012F2B0(int nMode)
{
    const char* pSource;
    switch (nMode)
    {
    case 0:
        pSource = g_00000001418F93D0;
        break;
    case 1:
        pSource = g_00000001418F8E40;
        break;
    case 2:
        pSource = sub_000000014012F310() ? g_00000001418F9F30 : g_00000001418F93D0;
        break;
    default:
        pSource = g_00000001418F93D0;
        break;
    }
    memcpy(g_00000001418FA580, pSource, 0x564);
    sub_000000014012E0B0();
}
