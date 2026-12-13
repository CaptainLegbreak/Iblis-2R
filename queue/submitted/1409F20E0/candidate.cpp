// Skips blanks (NUL, tab, LF, FF, CR, space) and %-comments up to the end of their line.
struct sub_00000001409F20E0Strc
{
    const unsigned char* pCur;
    const unsigned char* pBegin;
    const unsigned char* pEnd;
};

// 0x00000001409F20E0
void sub_00000001409F20E0(sub_00000001409F20E0Strc* p)
{
    const unsigned char* pEnd = p->pEnd;
    const unsigned char* s = p->pCur;
    for (; s < pEnd; ++s)
    {
        unsigned char c = *s;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == 0)
            continue;
        if (c != '%')
            break;
        do
        {
            unsigned char d = *s;
            if (d == '\r' || d == '\n')
                break;
            ++s;
        } while (s < pEnd);
    }
    p->pCur = s;
}
