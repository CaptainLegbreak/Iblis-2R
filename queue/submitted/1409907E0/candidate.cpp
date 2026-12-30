// src/psnames/pstables.h of FreeType 2.9.1 (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and contributors), cut to what the function needs: ft_get_adobe_glyph_index.
// The compressed trie of the Adobe Glyph List: two bytes of root header, 52 root offsets, then the nodes.
extern const unsigned char g_000000014157EBE0[];   // 0x000000014157EBE0
#define ft_adobe_glyph_list g_000000014157EBE0

// 0x00000001409907E0
unsigned long sub_00000001409907E0(const char* name, const char* limit)
{
    int c = 0;
    int count, min, max;
    const unsigned char* p = ft_adobe_glyph_list;

    if (name == 0 || name >= limit)
        goto NotFound;

    c = *name++;
    count = 52;     // p[1]: the compiler knew the table's contents
    p += 2;

    min = 0;
    max = count;

    while (min < max)
    {
        int mid = (min + max) >> 1;
        const unsigned char* q = p + mid * 2;
        int c2;

        q = ft_adobe_glyph_list + (((int)q[0] << 8) | q[1]);

        c2 = q[0] & 127;
        if (c2 == c)
        {
            p = q;
            goto Found;
        }
        if (c2 < c)
            min = mid + 1;
        else
            max = mid;
    }
    goto NotFound;

Found:
    for (;;)
    {
        // assert (*p & 127) == c
        if (name >= limit)
        {
            if ((p[0] & 128) == 0 && (p[1] & 128) != 0)
                return (unsigned long)(((int)p[2] << 8) | p[3]);

            goto NotFound;
        }
        c = *name++;
        if (p[0] & 128)
        {
            p++;
            if (c != (p[0] & 127))
                goto NotFound;

            continue;
        }

        p++;
        count = p[0] & 127;
        if (p[0] & 128)
            p += 2;

        p++;

        for (; count > 0; count--, p += 2)
        {
            int offset = ((int)p[0] << 8) | p[1];
            const unsigned char* q = ft_adobe_glyph_list + offset;

            if (c == (q[0] & 127))
            {
                p = q;
                goto NextIter;
            }
        }
        goto NotFound;

    NextIter:
        ;
    }

NotFound:
    return 0;
}
