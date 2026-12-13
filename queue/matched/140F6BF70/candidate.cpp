struct Value_140F6BF70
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
struct Owner_140F6BF70
{
    int nType;                      // 0x00
    char _pad04[0x88 - 0x04];
    Value_140F6BF70 tValue;         // 0x88

    void sub_0000000140F5D2B0();   // 0x0000000140F5D2B0
    Owner_140F6BF70* sub_0000000140F6BF70(const Value_140F6BF70* pValue);
};

// 0x0000000140F6BF70
Owner_140F6BF70* Owner_140F6BF70::sub_0000000140F6BF70(const Value_140F6BF70* pValue)
{
    sub_0000000140F5D2B0();
    new (&tValue) Value_140F6BF70(*pValue);
    nType = 4;
    return this;
}
