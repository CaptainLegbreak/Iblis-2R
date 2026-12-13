struct Vec3_140F087D0
{
    float x;
    float y;
    float z;
};
struct Row_140F087D0
{
    float x;
    float y;
    float z;
    float w;
};
float sub_00000001400C7050(float fValue);   // 0x00000001400C7050
extern Row_140F087D0 g_0000000141D26940[];   // 0x0000000141D26940

// 0x0000000140F087D0
Vec3_140F087D0* sub_0000000140F087D0(Vec3_140F087D0* pOut, int nIndex)
{
    pOut->x = sub_00000001400C7050(g_0000000141D26940[nIndex].x);
    pOut->y = sub_00000001400C7050(g_0000000141D26940[nIndex].y);
    pOut->z = sub_00000001400C7050(g_0000000141D26940[nIndex].z);
    return pOut;
}
