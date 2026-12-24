struct Vec3_140FA6130
{
    float x;
    float y;
    float z;

    Vec3_140FA6130(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Shape_140FA6130
{
    float fRadiusSq;
    Vec3_140FA6130 vCenter;
    int aPad10[3];
    int nExtra;
};

// 0x0000000140FA6130
void sub_0000000140FA6130(Shape_140FA6130* pShape, float fRadius)
{
    pShape->fRadiusSq = fRadius * fRadius;
    pShape->vCenter = Vec3_140FA6130(0.0f, 0.0f, 0.0f);
    pShape->nExtra = 0;
}
