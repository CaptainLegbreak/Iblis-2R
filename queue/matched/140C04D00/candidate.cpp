// Ported by tools/clone_port.py from the verified 0x00000001406AE850 (sub_00000001406AE850): the same code once relocations are masked.
// Copy-constructs a record of three strings, two optional values and a block of settings from another one.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_1404D4C60
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct View_1408E7980
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_140035890* Block_140C53180(String_140035890* pString, const View_1404D4C60* pView);   // 0x00000001404D4C60
String_140035890* sub_00000001408E7980(String_140035890* pString, const View_1408E7980* pView);   // 0x00000001408E7980

struct Optional_1406AE850
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
};

struct Record_1406AE850
{
    char aName[0x58];                       // 0x00   string with a 60-character local buffer
    char aLabel[0x58];                      // 0x58   string with a 60-character local buffer
    char aKey[0x30];                        // 0xB0   string with a 16-character local buffer
    Optional_1406AE850 tOptionalE0;         // 0xE0
    Optional_1406AE850 tOptionalF0;         // 0xF0
    unsigned char n100;                     // 0x100
    int n104;                               // 0x104
    int n108;                               // 0x108
    int n10C;                               // 0x10C
    unsigned char n110;                     // 0x110
    unsigned char n111;                     // 0x111
    unsigned char n112;                     // 0x112
    unsigned char n113;                     // 0x113
    unsigned char n114;                     // 0x114
    unsigned char n115;                     // 0x115
    unsigned char n116;                     // 0x116
    unsigned char n117;                     // 0x117
    int n118;                               // 0x118
    int n11C;                               // 0x11C
};

inline void CopyOptional_1406AE850(Optional_1406AE850* pThis, const Optional_1406AE850* pOther)
{
    bool bHasValue = pOther->bHasValue;
    pThis->bHasValue = bHasValue;
    if (bHasValue)
        pThis->nValue = pOther->nValue;
}

// 0x0000000140C04D00
Record_1406AE850* sub_0000000140C04D00(Record_1406AE850* pThis, const Record_1406AE850* pOther)
{
    Block_140C53180((String_140035890*)pThis->aName, (const View_1404D4C60*)pOther->aName);
    Block_140C53180((String_140035890*)pThis->aLabel, (const View_1404D4C60*)pOther->aLabel);
    sub_00000001408E7980((String_140035890*)pThis->aKey, (const View_1408E7980*)pOther->aKey);
    CopyOptional_1406AE850(&pThis->tOptionalE0, &pOther->tOptionalE0);
    CopyOptional_1406AE850(&pThis->tOptionalF0, &pOther->tOptionalF0);
    pThis->n100 = pOther->n100;
    pThis->n104 = pOther->n104;
    pThis->n108 = pOther->n108;
    pThis->n10C = pOther->n10C;
    pThis->n110 = pOther->n110;
    pThis->n111 = pOther->n111;
    pThis->n112 = pOther->n112;
    pThis->n113 = pOther->n113;
    pThis->n114 = pOther->n114;
    pThis->n115 = pOther->n115;
    pThis->n116 = pOther->n116;
    pThis->n117 = pOther->n117;
    pThis->n118 = pOther->n118;
    pThis->n11C = pOther->n11C;
    return pThis;
}
