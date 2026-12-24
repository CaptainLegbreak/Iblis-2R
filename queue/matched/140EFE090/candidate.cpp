struct D2HandleStrc
{
    D2HandleStrc(void* pValue);   // 0x0000000140E8B8A0
    void* pValue;                           // 0x00
};

struct D2OwnerStrc
{
    void* pValue;                           // 0x00

    D2HandleStrc GetHandle() const;
};

// 0x0000000140EFE090
D2HandleStrc D2OwnerStrc::GetHandle() const
{
    return D2HandleStrc(pValue);
}
