// 0x00000001413A66C0
char* sub_00000001413A66C0(char* szText)
{
    char* szResult = szText;
    if (szText)
    {
        char nChar;
        do
        {
            nChar = *szText;
            nChar = (unsigned char)(nChar - 'A') <= 25 ? nChar + 32 : nChar;
            *szText++ = nChar;
        } while (nChar);
    }
    return szResult;
}
