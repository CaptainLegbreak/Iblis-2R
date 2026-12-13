#pragma float_control(precise, off)
struct Vector_140F142C0 { float v[3]; };
struct Object_140F142C0;
Vector_140F142C0* sub_0000000140EDB450(const Object_140F142C0* pThis, Vector_140F142C0* pOut);   // 0x0000000140EDB450

// 0x0000000140F142C0
bool sub_0000000140F142C0(const Object_140F142C0* pThis)
{
    Vector_140F142C0 tExtent;
    const Vector_140F142C0* p = sub_0000000140EDB450(pThis, &tExtent);
    float f = p->v[1] * p->v[0] * p->v[2];
    return f == 0.0f;
}
