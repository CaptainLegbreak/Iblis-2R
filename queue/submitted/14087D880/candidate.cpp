struct alignas(16) Matrix
{
    float a[16];

    // Read through a member: the source is then known to be 16-byte aligned.
    const Matrix& Get() const { return *this; }
};

struct Source
{
    char aUnknown0[0x40];
    Matrix tMatrix;   // 0x40
};

struct Target
{
    char aUnknown0[0x260];
    Matrix tMatrix;   // 0x260
};

// 0x000000014087D880
void sub_000000014087D880(void*, const Source* pSource, void*, Target** ppTarget)
{
    (*ppTarget)->tMatrix = pSource->tMatrix.Get();
}
