// Skips a parenthesized literal string, the cursor on its opening '(': nested parentheses balance, and a backslash
// escapes one of ( ) \ b f n r t or starts an octal code of up to three digits. Leaves the cursor after the closing
// ')' and returns 0, or leaves it at the end and returns 3 when the text ends first.
// 0x00000001409F1C40
int sub_00000001409F1C40(const char** ppCursor, const char* pEnd)
{
    const char* p = *ppCursor;
    int nDepth = 0;
    int nResult = 3;
    while (p < pEnd)
    {
        char c = *p++;
        if (c == '\\')
        {
            if (p == pEnd)
                break;
            switch ((unsigned char)*p)
            {
            case '(':
            case ')':
            case '\\':
            case 'b':
            case 'f':
            case 'n':
            case 'r':
            case 't':
                ++p;
                break;
            default:
                for (unsigned int i = 0; i < 3 && p < pEnd && (unsigned char)(*p - '0') <= 7; ++i)
                    ++p;
                break;
            }
        }
        else if (c == '(')
            ++nDepth;
        else if (c == ')')
        {
            if (--nDepth == 0)
            {
                nResult = 0;
                break;
            }
        }
    }
    *ppCursor = p;
    return nResult;
}
