struct Range_14097F5C0
{
    float fMin;     // 0x00
    float fMax;     // 0x04
};

struct Series_14097F5C0
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    void* pEnd;         // 0x10
    Range_14097F5C0 tRange; // 0x18
    int nCount;         // 0x20

    Series_14097F5C0(Series_14097F5C0&& tOther);   // 0x000000014097F5C0
    // iblis: differs the series' move constructor, which the verified unit writes as a free function taking this and the other series
};

// An owning pointer: moving it leaves the source empty.
struct Owner_1409839B0
{
    void* p;

    Owner_1409839B0(Owner_1409839B0&& tOther) : p(tOther.p) { tOther.p = nullptr; }
};

// Plain settings copied as they are.
struct Block_1409839B0
{
    unsigned char aData[0x80];
};

struct Chart_1409839B0
{
    Owner_1409839B0 tFirst;                 // 0x00
    Owner_1409839B0 tSecond;                // 0x08
    Block_1409839B0 tBlock;                 // 0x10
    Series_14097F5C0 aSeries[6];            // 0x90

    Chart_1409839B0(Chart_1409839B0&& tOther);
};

// The move constructor: takes over both pointers and every series, and copies the settings.
// 0x00000001409839B0
Chart_1409839B0::Chart_1409839B0(Chart_1409839B0&& tOther) = default;
