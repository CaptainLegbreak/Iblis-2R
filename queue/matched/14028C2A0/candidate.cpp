extern "C" int __cdecl isdigit(int nChar);

// 0x000000014028C2A0
int sub_000000014028C2A0(void* pContext, const char* szText, int* pResult)
{
    *pResult = 1;
    int nValue = 0;
    while (isdigit(*szText))
    {
        nValue = nValue * 10 + *szText - '0';
        ++szText;
    }
    return nValue;
}
