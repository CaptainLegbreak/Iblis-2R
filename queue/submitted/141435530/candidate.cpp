// 0x0000000141435530
char* sub_0000000141435530(char* szText)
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
