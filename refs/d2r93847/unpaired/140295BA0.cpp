// blz::vector<T>::push_back(const T&) for a 0xB8-byte element: grows (0x140295C50) when full, takes the value from
// its new place when it lived inside the vector, copy-constructs it at the end (0x1402918C0) and bumps the size.

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct sub_0000000140295BA0_Element
{
    char _unk0x00[0xB8];

    sub_0000000140295BA0_Element(const sub_0000000140295BA0_Element& tOther);   // 0x00000001402918C0
};

struct sub_0000000140295BA0_Vector
{
    sub_0000000140295BA0_Element* pData;               // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity;                      // +0x10 (top bit: buffer not owned)

    unsigned long long capacity() const
    {
        return nCapacity & 0x7FFFFFFFFFFFFFFF;
    }

    void Grow(unsigned long long nMinCapacity);   // 0x0000000140295C50
    void push_back(const sub_0000000140295BA0_Element& tValue);
};

// 0x0000000140295BA0
void sub_0000000140295BA0_Vector::push_back(const sub_0000000140295BA0_Element& tValue)
{
    const long long nIndex = &tValue - pData;
    if (nSize == capacity())
    {
        Grow(capacity() + 1);
    }
    new (pData + nSize) sub_0000000140295BA0_Element((unsigned long long)nIndex < nSize ? pData[nIndex] : tValue);
    ++nSize;
}
