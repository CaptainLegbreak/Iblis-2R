// Runs 0x1408463F0 unless 0x140077E10 says so, and returns false.

bool sub_0000000140077E10();   // 0x0000000140077E10
void sub_00000001408463F0();   // 0x00000001408463F0

// 0x000000014013B330
bool sub_000000014013B330()
{
    if (!sub_0000000140077E10())
    {
        sub_00000001408463F0();
    }
    return false;
}
