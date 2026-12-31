struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
};
struct Quat
{
    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
    float w;    // 0x0C
};
// Turns a vector by a quaternion: v + 2 (q x c) + 2w c, with c = q x v. Returns the place of the result.
// The references to locals stand for the inlined vector helpers: with plain values the same instructions come out in other registers.
// 0x0000000140F67F20
Vector3* sub_0000000140F67F20(const Quat* pTurn, Vector3* pOut, const Vector3* pIn)
{
    const float fTwice = pTurn->w * 2.0f;
    const float fY = pIn->fY;
    const float fX = pIn->fX;
    const float fZ = pIn->fZ;
    const float& x = pTurn->x;
    const float y = pTurn->y;
    const float z = pTurn->z;

    const float cx = y * fZ - z * fY;
    float tcy = z * fX - x * fZ;
    float& cy = tcy;
    float tcz = x * fY - y * fX;
    float& cz = tcz;

    float tdx = y * cz - z * cy;
    float& dx = tdx;
    float tdy = z * cx - x * cz;
    float& dy = tdy;
    float dz = x * cy - y * cx;

    dx += dx;
    float tSumX = dx + fX;
    const float ty = dy * 2.0f;
    const float sy = cy * fTwice;
    const float sx = cx * fTwice;
    const float ry = ty + fY;
    const float fOutY = ry + sy;
    float tSumZ = dz + dz;
    tSumX += sx;
    float& fOutX = tSumX;
    tSumZ += fZ;
    float& rz = tSumZ;
    const float sz = cz * fTwice;
    const float fOutZ = rz + sz;

    pOut->fX = fOutX;
    pOut->fY = fOutY;
    pOut->fZ = fOutZ;
    return pOut;
}
