struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};

struct Message_141206890
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    String_14074CA20* pName;             // 0x18
    double fValue;                       // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B8F0(void* pTarget, unsigned long long nValue);   // 0x0000000140A6B8F0
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// The double's bits, as protobuf's fixed64 encoding writes them.
inline unsigned long long DoubleBits(double fValue)
{
    union
    {
        double f;
        unsigned long long n;
    } tValue;
    tValue.f = fValue;
    return tValue.n;
}

// Serializes a message with an optional string (field 1) and an optional double (field 2), then any unknown fields.
// 0x0000000141206890
void sub_0000000141206890(Message_141206890* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    if (pThis->HasBit(1))
    {
        const double fValue = pThis->fValue;
        sub_0000000140A6BA30(pOutput, 0x11);
        sub_0000000140A6B8F0(pOutput, DoubleBits(fValue));
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
