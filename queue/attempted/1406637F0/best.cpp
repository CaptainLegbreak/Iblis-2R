class Heap_14064DC20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Point_140664260 { char a[0x3C]; };
struct Span_140664260 { char a[0x10]; };

// Arrays that start in their own 128-entry buffer; a negative capacity marks the buffer as not owned.
struct PointArray_140664260
{
    Point_140664260* pData;             // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10
    Point_140664260 aInline[0x80];      // 0x18
    PointArray_140664260()
    {
        pData = aInline;
        nCapacity = (long long)0x8000000000000080ull;
        nSize = 0;
    }
    ~PointArray_140664260()
    {
        if (nCapacity >= 0)
            reinterpret_cast<Heap_14064DC20*>(g_0000000141998D18)->Free(pData);
    }
};

struct SpanArray_140664260
{
    Span_140664260* pData;              // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10
    Span_140664260 aInline[0x80];       // 0x18
    SpanArray_140664260()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = (long long)0x8000000000000080ull;
    }
    ~SpanArray_140664260()
    {
        if (nCapacity >= 0)
        {
            reinterpret_cast<Heap_14064DC20*>(g_0000000141998D18)->Free(pData);
            pData = 0;
        }
    }
};

// Outline built by 0x1406637F0; the extents are 26.6 fixed point.
struct Outline_140664260
{
    PointArray_140664260 tPoints;       // 0x0000
    SpanArray_140664260 tSpans;         // 0x1E18
    int nWidth;                         // 0x2630
    int nHeight;                        // 0x2634
    Outline_140664260() { nWidth = 0; nHeight = 0; }
    Outline_140664260& operator=(Outline_140664260&& tOther);   // 0x00000001406639C0
};

struct Font_140664260;
struct Glyph_140664260
{
    int nFont;                          // 0x00
    char unk0x04[0x45 - 0x04];
    bool bOutline;                      // 0x45
};
struct Style_140664260;

int sub_0000000140660E70(int nFont);   // 0x0000000140660E70
bool sub_0000000140661AE0(Font_140664260* pFont, Glyph_140664260* pGlyph, Outline_140664260* pOutline, float fScale, const Style_140664260* pStyle, int nFont);   // 0x0000000140661AE0

// Builds the glyph's outline in its own font; when that works and the glyph asks for an outline, clears it and builds
// it again in font 2.
// 0x00000001406637F0
void sub_00000001406637F0(Font_140664260* pFont, Glyph_140664260* pGlyph, Outline_140664260* pOutline, float fScale, const Style_140664260* pStyle)
{
    if (!sub_0000000140661AE0(pFont, pGlyph, pOutline, fScale, pStyle, sub_0000000140660E70(pGlyph->nFont)))
        return;
    if (!pGlyph->bOutline)
        return;
    Outline_140664260 tEmpty;
    *pOutline = static_cast<Outline_140664260&&>(tEmpty);
    sub_0000000140661AE0(pFont, pGlyph, pOutline, fScale, pStyle, sub_0000000140660E70(2));
}
