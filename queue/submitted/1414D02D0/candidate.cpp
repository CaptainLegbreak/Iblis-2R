extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// Constructor: an empty buffer, reserve room for the encoded size of nCount 8-byte items, then append them.
struct Buffer_1414D02D0
{
    void* pBegin;   // 0x00
    void* pEnd;     // 0x08
    void* pLimit;   // 0x10

    Buffer_1414D02D0(const void* pData, unsigned long long nCount);
    void SetTooLong();   // 0x00000001414D1860
    void Reserve(unsigned long long nSize);   // 0x00000001414D2E20
    void Append(const void* pData, unsigned long long nCount);   // 0x00000001414D03C0
};

// 0x00000001414D02D0
Buffer_1414D02D0::Buffer_1414D02D0(const void* pData, unsigned long long nCount)
{
    memset(this, 0, sizeof(*this));
    unsigned long long nBytes = nCount * 8 + 0x1B;
    if (nBytes >= 0xE00000000ull)
        SetTooLong();
    else
        Reserve(nBytes / 0x1C);
    Append(pData, nCount);
}
