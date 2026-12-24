extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// Constructor: an empty buffer, reserve room for the encoded size of nCount 8-byte items, then append them.
struct Buffer_141441CA0
{
    void* pBegin;   // 0x00
    void* pEnd;     // 0x08
    void* pLimit;   // 0x10

    Buffer_141441CA0(const void* pData, unsigned long long nCount);
    void SetTooLong();   // 0x0000000141443230
    void Reserve(unsigned long long nSize);   // 0x00000001414447F0
    void Append(const void* pData, unsigned long long nCount);   // 0x0000000141441D90
};

// 0x0000000141441CA0
Buffer_141441CA0::Buffer_141441CA0(const void* pData, unsigned long long nCount)
{
    memset(this, 0, sizeof(*this));
    unsigned long long nBytes = nCount * 8 + 0x1B;
    if (nBytes >= 0xE00000000ull)
        SetTooLong();
    else
        Reserve(nBytes / 0x1C);
    Append(pData, nCount);
}
