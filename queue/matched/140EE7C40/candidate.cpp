struct Value_140EE7C40
{
    void* pFirst;
    unsigned long long nSecond;
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// A variant-like holder: assigning a value resets the old one, constructs the new one in place and sets its type.
struct Owner_140EE7C40
{
    int nType;                      // 0x00
    char _pad04[0x88 - 0x04];
    Value_140EE7C40 tValue;         // 0x88

    void sub_0000000140ED8F80();   // 0x0000000140ED8F80
    Owner_140EE7C40* sub_0000000140EE7C40(const Value_140EE7C40* pValue);
};

// 0x0000000140EE7C40
Owner_140EE7C40* Owner_140EE7C40::sub_0000000140EE7C40(const Value_140EE7C40* pValue)
{
    sub_0000000140ED8F80();
    new (&tValue) Value_140EE7C40(*pValue);
    nType = 4;
    return this;
}
