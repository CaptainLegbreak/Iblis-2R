int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400649E0

// Writes a 16-byte IPv6 address as text: eight hex groups separated by colons, with the longest run of two or more
// zero groups shortened to "::".
// 0x000000014081C0D0
void sub_000000014081C0D0(const unsigned char* src, char* dst)
{
    struct
    {
        int base;
        int len;
    } best, cur;
    unsigned short words[8];
    int i;

    for (i = 0; i < 8; i++)
        words[i] = (unsigned short)((unsigned short)(src[i * 2] << 8) | src[i * 2 + 1]);

    best.base = -1;
    cur.base = -1;
    cur.len = 0;
    best.len = 0;

    for (i = 0; i < 8; i++)
    {
        if (words[i] != 0)
        {
            if (cur.base != -1)
            {
                if (best.base == -1 || cur.len > best.len)
                    best = cur;
                cur.base = -1;
            }
        }
        else if (cur.base == -1)
        {
            cur.base = i;
            cur.len = 1;
        }
        else
        {
            cur.len++;
        }
    }
    if (cur.base != -1)
    {
        if (best.base == -1 || cur.len > best.len)
            best = cur;
    }
    if (best.base != -1 && best.len < 2)
        best.base = -1;

    char* tp = dst;
    for (i = 0; i < 8; i++)
    {
        // Inside the best run of zeros: one colon stands for all of them.
        if (best.base != -1 && i >= best.base && i < best.base + best.len)
        {
            if (i == best.base)
                *tp++ = ':';
            continue;
        }
        if (i != 0)
            *tp++ = ':';
        tp += sub_00000001400649E0(tp, (void*)0x7FFFFFFF, "%x", words[i]);
    }
    // A trailing run of zeros needs its closing colon.
    if (best.base != -1 && best.base + best.len == 8)
        *tp++ = ':';
    *tp = '\0';
}
