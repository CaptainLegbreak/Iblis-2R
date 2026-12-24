struct Entry_1402AF080
{
    int nKind;                              // 0x00
    int nParent;                            // 0x04
    int a08[4];
};
extern const Entry_1402AF080 g_0000000141570948[15];   // 0x0000000141570948
extern const int g_00000001416440D0[];   // 0x00000001416440D0

struct Box_1402AF080 { int x, y, w, h; };

struct Layout_1402AF080
{
    char pad00[8];
    Box_1402AF080 aBoxes[15];               // 0x08
    char padF8[8];
    int aColumn[30];                        // 0x100
    int aRow[30];                           // 0x178
};

// Whether a box may be shown: it overlaps none of the boxes before it but its parent, and its place on the parent fits.
// 0x00000001402AF080
int sub_00000001402AF080(Layout_1402AF080* pThis, int nIndex)
{
    long long n = nIndex;
    int nParent = g_0000000141570948[n].nParent;
    if (nIndex > 0) for (long long i = 0; i < n; ++i)
    {
        if (i == nParent)
            continue;
        const Box_1402AF080& a = pThis->aBoxes[n];
        const Box_1402AF080& b = pThis->aBoxes[i];
        int dx = a.x < b.x ? b.x - a.w - a.x : a.x - b.w - b.x;
        int dy = a.y < b.y ? b.y - a.h - a.y : a.y - b.h - b.y;
        if (dx < 0 && dy < 0)
            return 0;
    }
    switch (g_0000000141570948[n].nKind)
    {
    case 1:
        return g_00000001416440D0[(long long)(pThis->aColumn[nParent] + pThis->aRow[nParent] * 4) * 8 + (pThis->aColumn[n] + pThis->aRow[n] * 4)];
    case 17:
        for (long long i = 0; i < 15; ++i)
            if (i != n && g_0000000141570948[i].nParent == nParent && pThis->aColumn[n] == pThis->aColumn[i])
                return 0;
        break;
    }
    return 1;
}
