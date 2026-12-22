struct Entry_1402F6E90
{
    int nKind;                              // 0x00
    int nParent;                            // 0x04
    int a08[4];
};
extern const Entry_1402F6E90 g_0000000141642648[15];   // 0x0000000141642648
extern const int g_00000001417305A0[];   // 0x00000001417305A0

struct Box_1402F6E90 { int x, y, w, h; };

struct Layout_1402F6E90
{
    char pad00[8];
    Box_1402F6E90 aBoxes[15];               // 0x08
    char padF8[8];
    int aColumn[30];                        // 0x100
    int aRow[30];                           // 0x178
};

// Whether a box may be shown: it overlaps none of the boxes before it but its parent, and its place on the parent fits.
// 0x00000001402F6E90
int sub_00000001402F6E90(Layout_1402F6E90* pThis, int nIndex)
{
    long long n = nIndex;
    int nParent = g_0000000141642648[n].nParent;
    if (nIndex > 0) for (long long i = 0; i < n; ++i)
    {
        if (i == nParent)
            continue;
        const Box_1402F6E90& a = pThis->aBoxes[n];
        const Box_1402F6E90& b = pThis->aBoxes[i];
        int dx = a.x < b.x ? b.x - a.w - a.x : a.x - b.w - b.x;
        int dy = a.y < b.y ? b.y - a.h - a.y : a.y - b.h - b.y;
        if (dx < 0 && dy < 0)
            return 0;
    }
    switch (g_0000000141642648[n].nKind)
    {
    case 1:
        return g_00000001417305A0[(long long)(pThis->aColumn[nParent] + pThis->aRow[nParent] * 4) * 8 + (pThis->aColumn[n] + pThis->aRow[n] * 4)];
    case 17:
        for (long long i = 0; i < 15; ++i)
            if (i != n && g_0000000141642648[i].nParent == nParent && pThis->aColumn[n] == pThis->aColumn[i])
                return 0;
        break;
    }
    return 1;
}
