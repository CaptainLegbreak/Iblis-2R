struct Offsets_140F18FC0
{
    unsigned int a[12];
};

struct Source_140F18FC0
{
    unsigned int n0;
    unsigned int nValue;            // 0x04
};

inline unsigned long long Pack4_140F18FC0(const unsigned int* p)
{
    return ((unsigned long long)((p[3] << 16) | (unsigned long long)p[2]) << 32) | (p[1] << 16) | (unsigned long long)p[0];
}

// For each source value, writes twelve 16-bit values (as three qwords): the value in every lane plus the twelve offsets.
// 0x0000000140F18FC0
void sub_0000000140F18FC0(Offsets_140F18FC0** ppOffsets, const Source_140F18FC0* pSource, unsigned short* pOut, unsigned int nCount)
{
    unsigned short* pEnd = pOut + nCount * 12;
    const Offsets_140F18FC0* pTable = *ppOffsets;
    unsigned long long q0 = Pack4_140F18FC0(&pTable->a[0]);
    unsigned long long q1 = Pack4_140F18FC0(&pTable->a[4]);
    unsigned long long q2 = Pack4_140F18FC0(&pTable->a[8]);
    for (; pOut < pEnd; pOut += 12, ++pSource)
    {
        unsigned long long v = pSource->nValue;
        unsigned long long d = (unsigned int)(pSource->nValue << 16) | v;
        unsigned long long c = (d << 32) | d;
        unsigned long long* pQuads = reinterpret_cast<unsigned long long*>(pOut);
        pQuads[0] = c + q0;
        pQuads[1] = c + q1;
        pQuads[2] = c + q2;
    }
}
