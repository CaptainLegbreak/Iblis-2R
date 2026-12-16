struct Vec3_14101CF60
{
    float x;
    float y;
    float z;

    Vec3_14101CF60(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Shape_14101CF60
{
    float fRadiusSq;
    Vec3_14101CF60 vCenter;
    int nExtra;
};

// 0x000000014101CF60
void sub_000000014101CF60(Shape_14101CF60* pShape, float fRadius)
{
    pShape->fRadiusSq = fRadius * fRadius;
    pShape->vCenter = Vec3_14101CF60(0.0f, 0.0f, 0.0f);
    pShape->nExtra = 0;
}
