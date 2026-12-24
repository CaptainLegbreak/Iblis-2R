struct Code_140698A70
{
    int nId;            // 0x00
    char szCode[4];     // 0x04
};

// 0x0000000140698A70
void sub_0000000140698A70(Code_140698A70* pCode, const char* szText)
{
    if (!szText[0])
    {
        pCode->szCode[0] = ' ';
        pCode->szCode[1] = ' ';
        pCode->szCode[2] = ' ';
        pCode->szCode[3] = ' ';
        return;
    }
    pCode->szCode[0] = szText[0];
    if (!szText[1])
    {
        pCode->szCode[1] = ' ';
        pCode->szCode[2] = ' ';
        pCode->szCode[3] = ' ';
        return;
    }
    pCode->szCode[1] = szText[1];
    char c = szText[2];
    pCode->szCode[3] = ' ';
    pCode->szCode[2] = c == 0 ? ' ' : c;
}
