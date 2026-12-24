struct Vec3_140F98C90
{
    float x;
    float y;
    float z;

    Vec3_140F98C90(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Shape_140F98C90
{
    float fRadiusSq;
    Vec3_140F98C90 vCenter;
    int nExtra;
};

// 0x0000000140F98C90
void sub_0000000140F98C90(Shape_140F98C90* pShape, float fRadius)
{
    pShape->fRadiusSq = fRadius * fRadius;
    pShape->vCenter = Vec3_140F98C90(0.0f, 0.0f, 0.0f);
    pShape->nExtra = 0;
}
