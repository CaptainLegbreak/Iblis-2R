// 0x00000001414354F0
char* sub_00000001414354F0(char* szText)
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
