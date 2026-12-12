struct Vec3_141071D00 { float x, y, z; };
struct Box_141071D00 { char pad[0x60]; Vec3_141071D00 vSize; float GetSurfaceArea() const; };

// 0x0000000141071D00
float Box_141071D00::GetSurfaceArea() const
{
    const Vec3_141071D00& v = vSize;
    float fYZ = v.y * v.z; float fSum = v.y + v.z; return fSum * v.x * 2.0f + fYZ * 2.0f;
}
