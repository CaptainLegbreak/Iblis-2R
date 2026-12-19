// Returns the type descriptor built on first use: the two type ids, empty name, element size 4, and the
// callbacks (an empty manager and this getter).
int sub_00000001408B5640();   // 0x00000001408B5640
int sub_0000000140087430();   // 0x0000000140087430
// iblis: differs a folded do-nothing function used here as a callback slot

struct Span_1408892F0
{
    void* pFirst;
    unsigned long long nSecond;
};

struct Record_1408892F0
{
    int n0;
    int n4;
    Span_1408892F0 tSpan;
};

inline Span_1408892F0 EmptySpan_1408892F0()
{
    Span_1408892F0 tSpan;
    tSpan.pFirst = nullptr;
    tSpan.nSecond = 0;
    return tSpan;
}

#include <emmintrin.h>
struct Block_1408892F0 { __m128i v; };
struct Descriptor_1408892F0;
Descriptor_1408892F0* sub_00000001408892F0();

struct Descriptor_1408892F0
{
    Record_1408892F0 tRecord;               // 0x00
    int n18;                                // 0x18
    Block_1408892F0 tSpan20;                 // 0x20
    unsigned long long nSize;               // 0x30
    int n38;                                // 0x38
    unsigned short n3C;                     // 0x3C
    unsigned short n3E;                     // 0x3E
    int n40;                                // 0x40
    unsigned short n44;                     // 0x44
    unsigned long long n48;                 // 0x48
    void* pfn50;                            // 0x50
    void* pfn58;                            // 0x58
    void* pfn60;                            // 0x60
    void* p68;                              // 0x68
    Block_1408892F0 tSpan70;                 // 0x70
    Block_1408892F0 tSpan80;                 // 0x80
    void* p90;                              // 0x90

    __forceinline Descriptor_1408892F0()
    {
        int n0 = sub_00000001408B5640();
        int n4 = sub_00000001408B5640();
        tRecord.n0 = n0;
        Span_1408892F0 tEmpty = EmptySpan_1408892F0();
        tRecord.n4 = n4;
        tRecord.tSpan = tEmpty;
        n18 = 0;
        tSpan20 = Block_1408892F0();
        nSize = 0x2c;
        n38 = 0;
        n3C = 0;
        n3E = 1;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        pfn50 = (void*)&sub_0000000140087430;
        pfn58 = (void*)&sub_00000001408892F0;
        pfn60 = (void*)&sub_00000001408892F0;
        p68 = nullptr;
        tSpan70 = Block_1408892F0();
        tSpan80 = Block_1408892F0();
        p90 = nullptr;
    }
};

// 0x00000001408892F0
Descriptor_1408892F0* sub_00000001408892F0()
{
    static Descriptor_1408892F0 s_tDescriptor;
    return &s_tDescriptor;
}
