struct alignas(16) Matrix
{
    float a[12];

    // Read through a member: the source is then known to be 16-byte aligned.
    const Matrix& Get() const { return *this; }
};

struct Object
{
    char aUnknown0[0x60];
    Matrix tMatrix;   // 0x60
};

// 0x00000001405B0720
void sub_00000001405B0720(Object* pObject, const Matrix* pMatrix)
{
    pObject->tMatrix = pMatrix->Get();
}
