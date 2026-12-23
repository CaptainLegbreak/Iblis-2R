extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
// non-original split: the body as an inline function
__forceinline int Inner_L()
{
    static int s_nValue = (int)strlen("abc");
    return s_nValue;
}


// 0x00000001414DDBA0
int sub_00000001414DDBA0()
{
    return Inner_L();
}
