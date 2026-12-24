// Bounding box that spans two points.
struct Vector3_141063DE0
{
    float a[3];
    Vector3_141063DE0() {}
    Vector3_141063DE0(float x, float y, float z) { float v[3] = { x, y, z }; for (int i = 0; i < 3; ++i) a[i] = v[i]; }
};
struct Box_141063DE0
{
    Vector3_141063DE0 tMin;         // 0x00
    Vector3_141063DE0 tMax;         // 0x0C
};
inline float Min_141063DE0(float fA, float fB) { return fA < fB ? fA : fB; }
inline float Max_141063DE0(float fA, float fB) { return fA > fB ? fA : fB; }
// 0x141063DE0
Box_141063DE0* sub_0000000141063DE0(Box_141063DE0* pOut, const Vector3_141063DE0* pA, const Vector3_141063DE0* pB)
{
    pOut->tMin = Vector3_141063DE0(Min_141063DE0(pA->a[0], pB->a[0]), Min_141063DE0(pA->a[1], pB->a[1]), Min_141063DE0(pA->a[2], pB->a[2]));
    pOut->tMax = Vector3_141063DE0(Max_141063DE0(pA->a[0], pB->a[0]), Max_141063DE0(pA->a[1], pB->a[1]), Max_141063DE0(pA->a[2], pB->a[2]));
    return pOut;
}
