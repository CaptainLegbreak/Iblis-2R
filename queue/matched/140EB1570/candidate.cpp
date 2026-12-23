struct Byte2_140EB1570
{
    signed char x;
    signed char y;
};
struct Int2_140EB1570
{
    int x;
    int y;
    __forceinline Int2_140EB1570() {}
    __forceinline Int2_140EB1570(int a, int b) : x(a), y(b) {}
    __forceinline Int2_140EB1570& operator=(const Byte2_140EB1570& t) { return *this = Int2_140EB1570(t.x, t.y); }
};

// 0x0000000140EB1570
void sub_0000000140EB1570(const Byte2_140EB1570* pSrc_p, Int2_140EB1570* pDst, Int2_140EB1570* pEnd, const unsigned int* pIndices)
{
    const Byte2_140EB1570* pSrc = pSrc_p;
    for (; pDst < pEnd; ++pDst)
    {
        *pDst = pSrc[*pIndices++];
    }
}
