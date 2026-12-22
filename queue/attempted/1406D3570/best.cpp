class Heap_1406BD3D0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Point_1406D3E90 { char a[0x3C]; };
struct Span_1406D3E90 { char a[0x10]; };

// Arrays that start in their own 128-entry buffer; a negative capacity marks the buffer as not owned.
struct PointArray_1406D3E90
{
    Point_1406D3E90* pData;             // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10
    Point_1406D3E90 aInline[0x80];      // 0x18
    PointArray_1406D3E90()
    {
        pData = aInline;
        nCapacity = (long long)0x8000000000000080ull;
        nSize = 0;
    }
    ~PointArray_1406D3E90()
    {
        if (nCapacity >= 0)
            reinterpret_cast<Heap_1406BD3D0*>(g_0000000141A87F18)->Free(pData);
    }
};

struct SpanArray_1406D3E90
{
    Span_1406D3E90* pData;              // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10
    Span_1406D3E90 aInline[0x80];       // 0x18
    SpanArray_1406D3E90()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = (long long)0x8000000000000080ull;
    }
    ~SpanArray_1406D3E90()
    {
        if (nCapacity >= 0)
        {
            reinterpret_cast<Heap_1406BD3D0*>(g_0000000141A87F18)->Free(pData);
            pData = 0;
        }
    }
};

// Outline built by 0x1406D3570; the extents are 26.6 fixed point.
struct Outline_1406D3E90
{
    PointArray_1406D3E90 tPoints;       // 0x0000
    SpanArray_1406D3E90 tSpans;         // 0x1E18
    int nWidth;                         // 0x2630
    int nHeight;                        // 0x2634
    Outline_1406D3E90() { nWidth = 0; nHeight = 0; }
    Outline_1406D3E90& operator=(Outline_1406D3E90&& tOther);   // 0x00000001406D3740
};

struct Font_1406D3E90;
struct Glyph_1406D3E90
{
    int nFont;                          // 0x00
    char unk0x04[0x45 - 0x04];
    bool bOutline;                      // 0x45
};
struct Style_1406D3E90;

int sub_00000001406D0A10(int nFont);   // 0x00000001406D0A10
bool sub_00000001406D1840(Font_1406D3E90* pFont, Glyph_1406D3E90* pGlyph, Outline_1406D3E90* pOutline, float fScale, const Style_1406D3E90* pStyle, int nFont);   // 0x00000001406D1840

// Builds the glyph's outline in its own font; when that works and the glyph asks for an outline, clears it and builds
// it again in font 2.
// 0x00000001406D3570
void sub_00000001406D3570(Font_1406D3E90* pFont, Glyph_1406D3E90* pGlyph, Outline_1406D3E90* pOutline, float fScale, const Style_1406D3E90* pStyle)
{
    if (!sub_00000001406D1840(pFont, pGlyph, pOutline, fScale, pStyle, sub_00000001406D0A10(pGlyph->nFont)))
        return;
    if (!pGlyph->bOutline)
        return;
    Outline_1406D3E90 tEmpty;
    *pOutline = static_cast<Outline_1406D3E90&&>(tEmpty);
    sub_00000001406D1840(pFont, pGlyph, pOutline, fScale, pStyle, sub_00000001406D0A10(2));
}
