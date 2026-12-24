extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
// non-original split: the body as an inline function
__forceinline int Inner_L()
{
    static int s_nValue = (int)strlen("abc");
    return s_nValue;
}


// 0x000000014144F570
int sub_000000014144F570()
{
    return Inner_L();
}
