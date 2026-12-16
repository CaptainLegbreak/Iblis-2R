struct Vec3_14102A400
{
    float x;
    float y;
    float z;

    Vec3_14102A400(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Shape_14102A400
{
    float fRadiusSq;
    Vec3_14102A400 vCenter;
    int aPad10[3];
    int nExtra;
};

// 0x000000014102A400
void sub_000000014102A400(Shape_14102A400* pShape, float fRadius)
{
    pShape->fRadiusSq = fRadius * fRadius;
    pShape->vCenter = Vec3_14102A400(0.0f, 0.0f, 0.0f);
    pShape->nExtra = 0;
}
