struct Source_140FD1090
{
    void* p0;
    int n8;
    int nC;
};

struct Desc_140FD1090
{
    void* p0;
    int n8;
    int nC;
    int nKind;

    Desc_140FD1090(const Source_140FD1090& tFrom, int nFrom) : p0(tFrom.p0), n8(tFrom.n8), nC(tFrom.nC), nKind(nFrom) {}
};

struct Empty_140FD1090
{
    void* p0;
    unsigned long long n8;
    int nKind;

    explicit Empty_140FD1090(int nFrom) : p0(nullptr), n8(0), nKind(nFrom) {}
};

void sub_0000000140FCC920(void* pFirst, void* pSecond, void* pThird, int nCount, int nFlags, Desc_140FD1090* pDesc, Empty_140FD1090* pEmpty);   // 0x0000000140FCC920

// Wraps the source in a kind-0x20 descriptor with an empty kind-0x21 companion and passes both on.
// 0x0000000140FD1090
void sub_0000000140FD1090(const Source_140FD1090* pSource, void* pFirst, void* pThird, void* pSecond)
{
    Desc_140FD1090 tDesc(*pSource, 0x20);
    Empty_140FD1090 tEmpty(0x21);
    sub_0000000140FCC920(pFirst, pSecond, pThird, 3, 0, &tDesc, &tEmpty);
}
