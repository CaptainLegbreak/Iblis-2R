class Heap_14064DC20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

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
            reinterpret_cast<Heap_14064DC20*>((char*)&g_0000000141998D18)->Free(pData);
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
            reinterpret_cast<Heap_14064DC20*>((char*)&g_0000000141998D18)->Free(pData);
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
};

struct Font_140664260;
struct Glyph_140664260;
struct Style_140664260;
void sub_00000001406637F0(Font_140664260* pFont, Glyph_140664260* pGlyph, Outline_140664260* pOutline, float fScale, const Style_140664260* pStyle);   // 0x00000001406637F0

// Builds the glyph's outline and returns its size in whole pixels.
// 0x0000000140664260
void sub_0000000140664260(Font_140664260* pFont, Glyph_140664260* pGlyph, int* pSize, float fScale, const Style_140664260* pStyle)
{
    Outline_140664260 tOutline;
    sub_00000001406637F0(pFont, pGlyph, &tOutline, fScale, pStyle);
    pSize[0] = tOutline.nWidth >> 6;
    pSize[1] = tOutline.nHeight >> 6;
}
