// The unit vector of an axis: 1 in the entry nAxis, 0 in the other two.
struct Vec3_1410CFA70
{
    float a[3];
    Vec3_1410CFA70(unsigned int nAxis);
};

// 0x00000001410CFA70
Vec3_1410CFA70::Vec3_1410CFA70(unsigned int nAxis)
{
    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[nAxis] = 1.0f;
}
