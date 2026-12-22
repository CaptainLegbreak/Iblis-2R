struct Tag {}; struct TagD { ~TagD() {} }; struct TagC { TagC(); TagC(const TagC&); int v; }; struct S8 { float a, b; }; struct S16 { char* p; unsigned a, b; };
struct View {
    char* pData; unsigned int nCount, nStride;
    __forceinline View(char* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
    template <class T> __forceinline View(const T& t, unsigned int n) : pData((char*)&t), nCount(n), nStride(0) {}
    __forceinline View Slice(unsigned int nStart, unsigned int nEnd) const { return View(pData + nStart * nStride, nEnd - nStart, nStride); }
};
struct Visitor { virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void Invoke(const View& a, const View& b, const View& c, const View& d, unsigned int nMode); };
// 0x0000000140FE3500
bool sub_0000000140FE3500(const View& a, const View& b, const View& c, float, unsigned int nMode, unsigned int nStart, unsigned int nEnd, Visitor* pVisitor)
{
#define A(x) x.Slice(nStart, nEnd)
#define ZZ View(z, nEnd - nStart)
    const int y[1] = {0}; pVisitor->Invoke(A(a), A(b), A(c), View(y, nEnd - nStart), nMode);
    return true;
}
