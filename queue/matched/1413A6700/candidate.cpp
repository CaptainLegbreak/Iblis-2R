// 0x00000001413A6700
char* sub_00000001413A6700(char* szText)
{
    char* szResult = szText;
    if (szText)
    {
        char nChar;
        do
        {
            nChar = *szText;
            nChar = (unsigned char)(nChar - 'a') <= 25 ? nChar - 32 : nChar;
            *szText++ = nChar;
        } while (nChar);
    }
    return szResult;
}
