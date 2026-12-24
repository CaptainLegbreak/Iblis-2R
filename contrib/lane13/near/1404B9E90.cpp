struct Vec3_1404B9E90
{
    float v[3];
};

// 0x00000001404B9E90
Vec3_1404B9E90* sub_00000001404B9E90(Vec3_1404B9E90* pThis)
{
    { short i = 0; for (; i < 3; ++i) { pThis->v[i] = 3.402823466e+38F; } }
    return pThis;
}
