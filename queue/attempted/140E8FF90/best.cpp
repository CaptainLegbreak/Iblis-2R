#pragma float_control(precise, off)
struct Vector_140E8FF90 { float v[3]; };
struct Object_140E8FF90;
Vector_140E8FF90* sub_0000000140E57180(const Object_140E8FF90* pThis, Vector_140E8FF90* pOut);   // 0x0000000140E57180

// 0x0000000140E8FF90
bool sub_0000000140E8FF90(const Object_140E8FF90* pThis)
{
    Vector_140E8FF90 tExtent;
    const Vector_140E8FF90* p = sub_0000000140E57180(pThis, &tExtent);
    float f = p->v[1] * p->v[0] * p->v[2];
    return f == 0.0f;
}
