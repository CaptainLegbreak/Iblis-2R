union Value_1401EDBE0
{
    struct
    {
        unsigned long long nLow;
        unsigned long long nHigh;
    };
    struct
    {
        unsigned int nWord0;
        unsigned int nWord1;
        unsigned int nWord2;
        unsigned int nWord3;
    };

    Value_1401EDBE0() {}
    Value_1401EDBE0(unsigned long long nValue) : nLow(nValue) {}
};
struct Object_1401EDBE0
{
    char unk0x00[0x52];
    bool bReset;                            // 0x52
    char unk0x53[0x70 - 0x53];
    Value_1401EDBE0 tValue;                 // 0x70
    char unk0x80[0x168 - 0x80];
    float fSeconds;                         // 0x168
    char unk0x16C[0x19C - 0x16C];
    unsigned int nHighPart;                 // 0x19C
    char unk0x1A0[0x1A8 - 0x1A0];
    long long nNanoseconds;                 // 0x1A8

    Value_1401EDBE0 GetValue() const
    {
        if (bReset)
            return Value_1401EDBE0(0);
        return tValue;
    }
};

// 0x00000001401EDBE0
void sub_00000001401EDBE0(Object_1401EDBE0* pThis)
{
    pThis->nNanoseconds = (long long)(pThis->fSeconds * 1000000000.0f);
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(pThis->nHighPart) volatile*)&pThis->nHighPart = pThis->GetValue().nWord1;
}
