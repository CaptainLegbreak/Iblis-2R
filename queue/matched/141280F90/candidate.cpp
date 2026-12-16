struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30

struct UnknownNode_141280F90
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct UnknownRef_141280F90
{
    UnknownNode_141280F90* pNode;               // 0x00

    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_141280F90
{
    void* pVtbl;                            // 0x00
    UnknownRef_141280F90 tUnknown;          // 0x08
    char pad10[0x8];                        // 0x10
    union
    {
        String_14074CA20* pName;            // 0x18
        int nValue;                         // 0x18
    };
    int nCase;                              // 0x20
};

// Writes the set member of the oneof (1: a string, 2: a varint under tag 0x10), then any unknown fields.
// 0x0000000141280F90
void sub_0000000141280F90(Message_141280F90* pThis, void* pOutput)
{
    if (pThis->nCase == 1)
        sub_0000000140A7C730(pThis->nCase, pThis->pName, pOutput);
    if (pThis->nCase == 2)
    {
        int nValue = pThis->nValue;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pValue)
        pThis->tUnknown.Forward(pOutput);
}
