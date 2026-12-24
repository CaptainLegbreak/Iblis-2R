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
inline void ClearField_14137BB60(ProtoString_14132B2C0* pField, const ProtoString_14132B2C0* pDefault)
{
    if (pField != pDefault)
        pField->Clear();
}

// The child message: one string and one scalar.
struct Child_14137BB60
{
    const void* pVtbl;                  // 0x00
    ProtoString_14132B2C0 tUnknownFields;    // 0x08
    char aUnknown18[0x18];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_14132B2C0* pName;            // 0x38
    long long nValue;                   // 0x40

    void Clear(const ProtoString_14132B2C0* pDefault)
    {
        unsigned nBits = nHasBits;
        if (nBits & 3)
        {
            if (nBits & 1)
                ClearField_14137BB60(pName, pDefault);
            nValue = 0;
        }
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknownFields.Clear();
    }
};

// A protobuf message with a string, a child message and two scalars.
struct Msg_14137BB60
{
    const void* pVtbl;                  // 0x00
    ProtoString_14132B2C0 tUnknownFields;    // 0x08
    char aUnknown18[0x18];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    long long nFirst;                   // 0x38
    ProtoString_14132B2C0* pText;            // 0x40
    Child_14137BB60* pChild;            // 0x48
    int nSecond;                        // 0x50
};

// Resets every field that is set, then the presence bits and the unknown fields.
// 0x000000014137BB60
void sub_000000014137BB60(Msg_14137BB60* pThis)
{
    if (pThis->nHasBits & 0xF)
    {
        const ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
        pThis->nFirst = 0;
        pThis->nSecond = 0;
        if ((unsigned char)(pThis->nHasBits >> 2) & 1)
            ClearField_14137BB60(pThis->pText, pDefault);
        if ((unsigned char)(pThis->nHasBits >> 3) & 1 && pThis->pChild)
            pThis->pChild->Clear(pDefault);
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    pThis->tUnknownFields.Clear();
}
