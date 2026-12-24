struct sub_0000000140EB9D00_String
{
    char* pData;
    unsigned long long nLength;
    long long nCapacity;
};

extern int g_0000000141E76758; // 0x0000000141E76758
int sub_0000000140EC3160(char* pBuffer, const char* szFormat, ...); // 0x0000000140EC3160
void sub_0000000140775600(sub_0000000140EB9D00_String* pString, const char* pText, int nLength); // 0x0000000140775600

// 0x0000000140EB9D00
sub_0000000140EB9D00_String* sub_0000000140EB9D00(sub_0000000140EB9D00_String* pResult, int nValue)
{
    char szText[16];
    int nLength = sub_0000000140EC3160(szText, "%X", nValue - g_0000000141E76758);
    sub_0000000140775600(pResult, szText, nLength);
    return pResult;
}
