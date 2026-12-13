void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
// 0x0000000140D59830
int sub_0000000140D59830(void* pUnused, int nTimeUnit)
{
    switch (nTimeUnit)
    {
    case 0:
        break;
    case 1:
        return 2;
    case 2:
        return 4;
    default:
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Attempted to get invalid TimeUnit!");
        break;
    }
    return 1;
}
