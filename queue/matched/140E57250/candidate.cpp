extern "C" double fabs(double);
#pragma intrinsic(fabs)

static __declspec(noinline) float sub_00000001400AFBD0(float f);

// 0x00000001400AFBD0
static float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}

struct Vector_EDB520
{
    float x;
    float y;
    float z;
};

// 0x0000000140E57250
Vector_EDB520* sub_0000000140E57250(Vector_EDB520* pOut, const Vector_EDB520* pIn)
{
    pOut->x = sub_00000001400AFBD0(pIn->x);
    pOut->y = sub_00000001400AFBD0(pIn->y);
    pOut->z = sub_00000001400AFBD0(pIn->z);
    return pOut;
}
