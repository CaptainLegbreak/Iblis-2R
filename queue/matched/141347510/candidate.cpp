extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// A string held by pointer: text buffer and length.
struct ProtoString_14132B2C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08

    void Clear()
    {
        *pData = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

// Clears a string field unless it still points at the shared empty default.
inline void ClearField_141347510(ProtoString_14132B2C0* pField, const ProtoString_14132B2C0* pDefault)
{
    if (pField != pDefault)
        pField->Clear();
}

// A protobuf message with three string fields and four scalars.
struct Msg_141347510
{
    const void* pVtbl;                  // 0x00
    ProtoString_14132B2C0 tUnknownFields;    // 0x08
    char aUnknown18[0x18];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    long long nFirst;                   // 0x38
    ProtoString_14132B2C0* pSecond;          // 0x40
    ProtoString_14132B2C0* pThird;           // 0x48
    ProtoString_14132B2C0* pFourth;          // 0x50
    long long nFifth;                   // 0x58
    int nSixth;                         // 0x60
    int nSeventh;                       // 0x64
};

// Resets every field that is set, then the presence bits and the unknown fields.
// 0x0000000141347510
void sub_0000000141347510(Msg_141347510* pThis)
{
    if ((unsigned char)pThis->nHasBits)
    {
        const ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
        memset(&pThis->nFifth, 0, sizeof(pThis->nFifth) + sizeof(pThis->nSixth));
        pThis->nFirst = 0;
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
            ClearField_141347510(pThis->pSecond, pDefault);
        if ((unsigned char)(pThis->nHasBits >> 2) & 1)
            ClearField_141347510(pThis->pThird, pDefault);
        if ((unsigned char)(pThis->nHasBits >> 3) & 1)
            ClearField_141347510(pThis->pFourth, pDefault);
    }
    pThis->nSeventh = 0;
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    pThis->tUnknownFields.Clear();
}
