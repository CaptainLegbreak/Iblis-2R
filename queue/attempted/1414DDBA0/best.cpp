extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

// 0x00000001414DDBA0
int sub_00000001414DDBA0()
{
    static int s_nValue = (int)strlen("abc");
    return s_nValue;
}
