// Applies one entry of the object's table (the index clamped to the last entry): the parts the flags select (bit 0,
// 1, 2) and its double go to 0x140F60C70 with copies of the two vectors when any selected part is set; then the
// vectors and flags go to 0x140F61050.
struct Vec4_140F613E0
{
    float x, y, z, w;
    Vec4_140F613E0() = default;
    Vec4_140F613E0(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
};

struct Entry_140F613E0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pThird;                           // 0x10
    double dValue;                          // 0x18
};

struct Object_140F613E0
{
    char pad00[0x18];
    Entry_140F613E0* pEntries;              // 0x18
    unsigned int nEntries;                  // 0x20
};

void sub_0000000140F60C70(void* pFirst, void* pSecond, void* pThird, Vec4_140F613E0* pA, Vec4_140F613E0* pB, void* pContext, double* pValue);   // 0x0000000140F60C70
void sub_0000000140F61050(Vec4_140F613E0* pA, unsigned int nFlags, Object_140F613E0* pObject);   // 0x0000000140F61050

// 0x0000000140F613E0
void sub_0000000140F613E0(const Vec4_140F613E0* pA, const Vec4_140F613E0* pB, void* pContext, unsigned int nIndex, unsigned int nFlags, Object_140F613E0* pObject)
{
    Vec4_140F613E0 tA = *pA;
    Vec4_140F613E0 tB = *pB;
    Entry_140F613E0* pEntries = pObject->pEntries;
    unsigned int nEntries = pObject->nEntries;
    if (pEntries && nEntries)
    {
        bool bSecond = (nFlags >> 1) & 1;
        bool bThird = (nFlags >> 2) & 1;
        bool bFirst = nFlags & 1;
        nIndex = nEntries - 1 < nIndex ? nEntries - 1 : nIndex;
        void* pFirst = bFirst ? pEntries[nIndex].pFirst : nullptr;
        void* pSecond = bSecond ? pEntries[nIndex].pSecond : nullptr;
        void* pThird = bThird ? pEntries[nIndex].pThird : nullptr;
        double dValue = pEntries[nIndex].dValue;
        if (pFirst || pSecond || pThird)
            sub_0000000140F60C70(pFirst, pSecond, pThird, &tA, &tB, pContext, &dValue);
    }
    sub_0000000140F61050(&tA, nFlags, pObject);
}
