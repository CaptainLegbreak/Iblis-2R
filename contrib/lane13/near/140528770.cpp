struct Vec3_140528770
{
    float v[3];
};

// 0x0000000140528770
Vec3_140528770* sub_0000000140528770(Vec3_140528770* pThis)
{
    { short i = 0; for (; i < 3; ++i) { pThis->v[i] = 3.402823466e+38F; } }
    return pThis;
}
