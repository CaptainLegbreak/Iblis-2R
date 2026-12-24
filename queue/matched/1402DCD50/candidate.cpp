// 0x00000001402DCD50
bool sub_00000001402DCD50(int nChar)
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
