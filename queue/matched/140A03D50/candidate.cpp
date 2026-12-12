extern "C" int __cdecl strcmp(const char* pszLeft, const char* pszRight);

struct sub_0000000140A03D50_Interpreter
{
    char aUnk00[0x78];
    int nVersion;                           // 0x78
};

// 0x0000000140A03D50
int sub_0000000140A03D50(sub_0000000140A03D50_Interpreter* pThis, const char* pszName, int* pValue)
{
    if (strcmp(pszName, "interpreter-version") == 0)
    {
        *pValue = pThis->nVersion;
        return 0;
    }
    return 0xC;
}
