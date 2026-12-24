struct Vector3_140FDFB10
{
    float a[3];
};

struct Box_140FDFB10
{
    Vector3_140FDFB10 tMin;         // 0x00
    Vector3_140FDFB10 tMax;         // 0x0C
};

inline float Min_140FDFB10(float fA, float fB) { return fA < fB ? fA : fB; }
inline float Max_140FDFB10(float fA, float fB) { return fA > fB ? fA : fB; }

inline Vector3_140FDFB10 MakeVector_140FDFB10(float fX, float fY, float fZ)
{
    float aValues[3] = { fX, fY, fZ };
    Vector3_140FDFB10 tResult;
    for (int i = 0; i < 3; i++)
    {
        tResult.a[i] = aValues[i];
    }
    return tResult;
}

// Bounding box that spans two points.
// 0x140FDFB10
Box_140FDFB10* sub_0000000140FDFB10(Box_140FDFB10* pOut, const Vector3_140FDFB10* pA, const Vector3_140FDFB10* pB)
{
    pOut->tMin = MakeVector_140FDFB10(Min_140FDFB10(pA->a[0], pB->a[0]), Min_140FDFB10(pA->a[1], pB->a[1]), Min_140FDFB10(pA->a[2], pB->a[2]));
    pOut->tMax = MakeVector_140FDFB10(Max_140FDFB10(pA->a[0], pB->a[0]), Max_140FDFB10(pA->a[1], pB->a[1]), Max_140FDFB10(pA->a[2], pB->a[2]));
    return pOut;
}
