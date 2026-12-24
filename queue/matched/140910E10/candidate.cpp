struct Range_14090CA20
{
    float fMin;     // 0x00
    float fMax;     // 0x04
};

struct Series_14090CA20
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    void* pEnd;         // 0x10
    Range_14090CA20 tRange; // 0x18
    int nCount;         // 0x20

    Series_14090CA20(Series_14090CA20&& tOther);   // 0x000000014090CA20
    // iblis: differs the series' move constructor, which the verified unit writes as a free function taking this and the other series
};

// An owning pointer: moving it leaves the source empty.
struct Owner_140910E10
{
    void* p;

    Owner_140910E10(Owner_140910E10&& tOther) : p(tOther.p) { tOther.p = nullptr; }
};

// Plain settings copied as they are.
struct Block_140910E10
{
    unsigned char aData[0x80];
};

struct Chart_140910E10
{
    Owner_140910E10 tFirst;                 // 0x00
    Owner_140910E10 tSecond;                // 0x08
    Block_140910E10 tBlock;                 // 0x10
    Series_14090CA20 aSeries[6];            // 0x90

    Chart_140910E10(Chart_140910E10&& tOther);
};

// The move constructor: takes over both pointers and every series, and copies the settings.
// 0x0000000140910E10
Chart_140910E10::Chart_140910E10(Chart_140910E10&& tOther) = default;
