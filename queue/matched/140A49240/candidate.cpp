// Builds a lookup key: the object, a 32-bit fmix64 hash of the handle it reports (0 without an object), and its
// x/width/y/height packed as 4, 4, 11 and 11 bits (first and last values) with a marker bit above.
struct IHandle_0000000140A49240
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Touch();                                   // +0x10
};

struct IObject_0000000140A49240
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void GetHandle(IHandle_0000000140A49240** ppHandle);    // +0x38
};

struct Key_0000000140A49240
{
    IObject_0000000140A49240* pObject;      // 0x00
    unsigned int nHash;                     // 0x08
    unsigned int nPacked;                   // 0x0C
};

inline unsigned long long Fmix64_0000000140A49240(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

// 0x0000000140A49240
void sub_0000000140A49240(Key_0000000140A49240* pThis, IObject_0000000140A49240* pObject, int nX, int nWidth, int nY, int nHeight)
{
    IHandle_0000000140A49240* pHandle = 0;
    if (pObject)
    {
        pObject->GetHandle(&pHandle);
        pHandle->Touch();
    }
    pThis->pObject = pObject;
    pThis->nHash = static_cast<unsigned int>(Fmix64_0000000140A49240(reinterpret_cast<unsigned long long>(pHandle)));
    unsigned int nPacked = ((nHeight - 1 + nY) & 0x7FF) | 0x800;
    nPacked = (nPacked << 11) | (nY & 0x7FF);
    nPacked = (nPacked << 4) | ((nWidth - 1 + nX) & 0xF);
    nPacked = (nPacked << 4) | (nX & 0xF);
    pThis->nPacked = nPacked;
}
