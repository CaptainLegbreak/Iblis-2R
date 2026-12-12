struct Vec4_140F14CD0
{
    float x, y, z, w;
};

float sub_00000001400C7050(float fValue);   // 0x00000001400C7050

// 0x0000000140F14CD0
Vec4_140F14CD0* sub_0000000140F14CD0(Vec4_140F14CD0* pOut, const Vec4_140F14CD0* pIn)
{
    pOut->x = sub_00000001400C7050(pIn->x);
    pOut->y = sub_00000001400C7050(pIn->y);
    pOut->z = sub_00000001400C7050(pIn->z);
    pOut->w = sub_00000001400C7050(pIn->w);
    return pOut;
}
