struct Vec3_140F08820
{
    float x;
    float y;
    float z;
};
struct Row_140F08820
{
    float x;
    float y;
    float z;
    float w;
};
float sub_00000001400C7050(float fValue);   // 0x00000001400C7050
extern Row_140F08820 g_0000000141D269F0[];   // 0x0000000141D269F0

// 0x0000000140F08820
Vec3_140F08820* sub_0000000140F08820(Vec3_140F08820* pOut, int nIndex)
{
    pOut->x = sub_00000001400C7050(g_0000000141D269F0[nIndex].x);
    pOut->y = sub_00000001400C7050(g_0000000141D269F0[nIndex].y);
    pOut->z = sub_00000001400C7050(g_0000000141D269F0[nIndex].z);
    return pOut;
}
