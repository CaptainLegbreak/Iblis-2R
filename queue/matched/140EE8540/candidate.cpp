// The unit vector of an axis: 1 in the entry nAxis, 0 in the other three.
struct Vec4_140EE8540
{
    float a[4];
    Vec4_140EE8540(unsigned int nAxis);
};

// 0x0000000140EE8540
Vec4_140EE8540::Vec4_140EE8540(unsigned int nAxis)
{
    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 0.0f;
    a[nAxis] = 1.0f;
}
