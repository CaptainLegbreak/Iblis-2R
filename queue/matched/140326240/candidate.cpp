// 0x0000000140326240
bool sub_0000000140326240(int nChar)
{
    if ((nChar >= 'a' && nChar <= 'z') || (nChar >= 'A' && nChar <= 'Z') || (nChar >= '0' && nChar <= '9'))
    {
        return true;
    }

    switch (nChar)
    {
    case ' ':
    case '-':
    case '_':
        return true;
    }
    return false;
}
