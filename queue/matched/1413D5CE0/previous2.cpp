extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// A string held by pointer: text buffer and length.
struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08

    void Clear()
    {
        *pData = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs the shared empty string is read here through this unit's own string view

// Clears a string field unless it still points at the shared empty default.
inline void ClearField_1413D5CE0(ProtoString_1413B9650* pField, const ProtoString_1413B9650* pDefault)
{
    if (pField != pDefault)
        pField->Clear();
}

// A protobuf message with three string fields and four scalars.
struct Msg_1413D5CE0
{
    const void* pVtbl;                  // 0x00
    ProtoString_1413B9650 tUnknownFields;    // 0x08
    char aUnknown18[0x18];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    long long nFirst;                   // 0x38
    ProtoString_1413B9650* pSecond;          // 0x40
    ProtoString_1413B9650* pThird;           // 0x48
    ProtoString_1413B9650* pFourth;          // 0x50
    long long nFifth;                   // 0x58
    int nSixth;                         // 0x60
    int nSeventh;                       // 0x64
};

// Resets every field that is set, then the presence bits and the unknown fields.
// 0x00000001413D5CE0
void sub_00000001413D5CE0(Msg_1413D5CE0* pThis)
{
    if ((unsigned char)pThis->nHasBits)
    {
        const ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        memset(&pThis->nFifth, 0, sizeof(pThis->nFifth) + sizeof(pThis->nSixth));
        pThis->nFirst = 0;
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
            ClearField_1413D5CE0(pThis->pSecond, pDefault);
        if ((unsigned char)(pThis->nHasBits >> 2) & 1)
            ClearField_1413D5CE0(pThis->pThird, pDefault);
        if ((unsigned char)(pThis->nHasBits >> 3) & 1)
            ClearField_1413D5CE0(pThis->pFourth, pDefault);
    }
    pThis->nSeventh = 0;
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    pThis->tUnknownFields.Clear();
}
