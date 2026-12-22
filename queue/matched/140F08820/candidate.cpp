// Written from the disassembly.

extern "C" double fabs(double);
extern "C" float fabsf(float);
#pragma intrinsic(fabs)

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400C7050
__declspec(noinline) float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}
}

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
extern Row_140F08820 g_0000000141D269F0[];   // 0x0000000141D269F0

// 0x0000000140F08820
Vec3_140F08820* sub_0000000140F08820(Vec3_140F08820* pOut, int nIndex)
{
    long long nRow = (long long)nIndex << 2;
    const float* pTable = &g_0000000141D269F0[0].x;
    pOut->x = sub_00000001400C7050(pTable[nRow]);
    pOut->y = sub_00000001400C7050(pTable[nRow + 1]);
    pOut->z = sub_00000001400C7050(pTable[nRow + 2]);
    return pOut;
}
