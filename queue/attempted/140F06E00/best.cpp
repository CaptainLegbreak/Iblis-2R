struct Vec3_140F06E00
{
    float x;
    float y;
    float z;
};

struct Row_140F06E00
{
    float x;
    float y;
    float z;
    float w;
};

struct Matrix_140F06E00
{
    Row_140F06E00 rows[4];

    Vec3_140F06E00 TransformPoint(const float* pVector) const;
};

// 0x0000000140F06E00
Vec3_140F06E00 Matrix_140F06E00::TransformPoint(const float* pVector) const
{
    Vec3_140F06E00 result = *reinterpret_cast<const Vec3_140F06E00*>(&rows[3]);
    const Row_140F06E00* pRow = rows;
    for (unsigned long long n = 3; n != 0; --n)
    {
        float fScale = *pVector++;
        result.x += fScale * pRow->x;
        result.y += pRow->y * fScale;
        result.z += pRow->z * fScale;
        ++pRow;
    }
    return result;
}
