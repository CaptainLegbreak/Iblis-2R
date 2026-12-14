struct Vector_1409320F0
{
    float aValues[3];
};

inline float Min_1409320F0(float fA, float fB) { return fA < fB ? fA : fB; }
inline float Max_1409320F0(float fA, float fB) { return fA > fB ? fA : fB; }

inline Vector_1409320F0 MinVector_1409320F0(const Vector_1409320F0& a, const Vector_1409320F0& b)
{
    Vector_1409320F0 tResult;
    tResult.aValues[0] = Min_1409320F0(a.aValues[0], b.aValues[0]);
    tResult.aValues[1] = Min_1409320F0(a.aValues[1], b.aValues[1]);
    tResult.aValues[2] = Min_1409320F0(a.aValues[2], b.aValues[2]);
    return tResult;
}

inline Vector_1409320F0 MaxVector_1409320F0(const Vector_1409320F0& a, const Vector_1409320F0& b)
{
    Vector_1409320F0 tResult;
    tResult.aValues[0] = Max_1409320F0(a.aValues[0], b.aValues[0]);
    tResult.aValues[1] = Max_1409320F0(a.aValues[1], b.aValues[1]);
    tResult.aValues[2] = Max_1409320F0(a.aValues[2], b.aValues[2]);
    return tResult;
}

// An axis-aligned box.
struct Box_1409320F0
{
    Vector_1409320F0 tMin;                      // 0x00
    Vector_1409320F0 tMax;                      // 0x0C
};

// Grows the box to also cover pOther.
// 0x00000001409320F0
void sub_00000001409320F0(Box_1409320F0* pBox, const Box_1409320F0* pOther)
{
    pBox->tMin = MinVector_1409320F0(pBox->tMin, pOther->tMin);
    pBox->tMax = MaxVector_1409320F0(pBox->tMax, pOther->tMax);
}
