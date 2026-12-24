struct Array_140510950;
void sub_0000000140510950(Array_140510950* pThis, Array_140510950* pFrom);   // 0x0000000140510950

struct SmallVector_14050E620
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[4 * 0x18];                 // 0x18

    SmallVector_14050E620(SmallVector_14050E620&& tOther)
    {
        nCount = 0;
        pData = aInline;
        nCapacity = 0x8000000000000004ull;
        sub_0000000140510950(reinterpret_cast<Array_140510950*>(this), reinterpret_cast<Array_140510950*>(&tOther));
    }
};
struct Track_14050E620
{
    SmallVector_14050E620 tKeys;            // 0x00
    int nA;                                 // 0x78
    int nB;                                 // 0x7C
    int nC;                                 // 0x80
    int nD;                                 // 0x84

    Track_14050E620(Track_14050E620&& tOther)
        : tKeys(static_cast<SmallVector_14050E620&&>(tOther.tKeys)), nA(tOther.nA), nB(tOther.nB), nC(tOther.nC), nD(tOther.nD) {}
};
struct Four_14050E620 { float a, b, c, d; };
struct Object_14050E620
{
    Track_14050E620 tFirst;                 // 0x000
    Track_14050E620 tSecond;                // 0x088
    Track_14050E620 tThird;                 // 0x110
    Track_14050E620 tFourth;                // 0x198
    int n220;                               // 0x220
    int n224;                               // 0x224
    Four_14050E620 t228;                    // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    unsigned long long n248;                // 0x248

    Object_14050E620(Object_14050E620&& tOther);   // 0x000000014050E620
};

// Move constructor: four key tracks, then the plain values.
// 0x000000014050E620
Object_14050E620::Object_14050E620(Object_14050E620&& tOther)
    : tFirst(static_cast<Track_14050E620&&>(tOther.tFirst)), tSecond(static_cast<Track_14050E620&&>(tOther.tSecond)),
      tThird(static_cast<Track_14050E620&&>(tOther.tThird)), tFourth(static_cast<Track_14050E620&&>(tOther.tFourth)),
      n220(tOther.n220), n224(tOther.n224), t228(tOther.t228), n238(tOther.n238), n23C(tOther.n23C), n240(tOther.n240),
      n244(tOther.n244), n248(tOther.n248)
{
}
