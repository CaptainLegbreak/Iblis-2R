struct Vec3_140FEDA30 { float x, y, z; };
struct Box_140FEDA30 { char pad[0x60]; Vec3_140FEDA30 vSize; float GetSurfaceArea() const; };

// 0x0000000140FEDA30
float Box_140FEDA30::GetSurfaceArea() const
{
    const Vec3_140FEDA30& v = vSize;
    float fYZ = v.y * v.z; float fSum = v.y + v.z; float fXSum2 = fSum * v.x * 2.0f; return fXSum2 + fYZ * 2.0f;
}
