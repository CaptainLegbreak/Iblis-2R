void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// 0x0000000140B95E30
void sub_0000000140B95E30(void* pContext, const int* pResult)
{
    if (*pResult != 0)
    {
        sub_0000000140B57020("D2FriendsService", 4, "<>", 0, "Got error trying to set presence!");
    }
}
