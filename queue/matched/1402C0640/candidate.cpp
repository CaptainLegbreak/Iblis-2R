extern "C" int __cdecl isdigit(int nChar);

// 0x00000001402C0640
int sub_00000001402C0640(void* pContext, const char* szText, int* pResult)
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
