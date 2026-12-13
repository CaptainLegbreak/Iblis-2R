struct sub_0000000140F3E030_String
{
    char* pData;
    unsigned long long nLength;
    long long nCapacity;
};

extern int g_0000000141F659C8; // 0x0000000141F659C8
int sub_0000000140F47490(char* pBuffer, const char* szFormat, ...); // 0x0000000140F47490
void sub_00000001407E6720(sub_0000000140F3E030_String* pString, const char* pText, int nLength); // 0x00000001407E6720

// 0x0000000140F3E030
sub_0000000140F3E030_String* sub_0000000140F3E030(sub_0000000140F3E030_String* pResult, int nValue)
{
    char szText[16];
    int nLength = sub_0000000140F47490(szText, "%X", nValue - g_0000000141F659C8);
    sub_00000001407E6720(pResult, szText, nLength);
    return pResult;
}
