// Skips whitespace and '%' comments in a text reader, then parses the next value.
struct Reader_1409F3200
{
    const unsigned char* pCur;              // 0x00
    char aUnk08[0x08];
    const unsigned char* pEnd;              // 0x10
};

bool sub_00000001409F2460(Reader_1409F3200* pReader, const unsigned char* pEnd, unsigned int nFlags, void* pOut, int nDepth);   // 0x00000001409F2460

// 0x00000001409F3200
bool sub_00000001409F3200(Reader_1409F3200* pReader, unsigned int nFlags, void* pOut, int nDepth)
{
    const unsigned char* p = pReader->pCur;
    const unsigned char* pEnd = pReader->pEnd;
    for (; p < pEnd; ++p)
    {
        unsigned char c = *p;
        if (c <= ' ' && ((1ull << c) & 0x100003601ull))
            continue;
        if (c != '%')
            break;
        do
        {
            char ch = *(const char*)p;
            if (ch == '\r' || ch == '\n')
                break;
            ++p;
        } while (p < pEnd);
    }
    pReader->pCur = p;
    return sub_00000001409F2460(pReader, pEnd, nFlags, pOut, nDepth);
}
