void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// 0x0000000140C10AF0
void sub_0000000140C10AF0(void* pContext, const int* pResult)
{
    if (*pResult != 0)
    {
        sub_0000000140BD1C10("D2FriendsService", 4, "<>", 0, "Got error trying to set presence!");
    }
}
