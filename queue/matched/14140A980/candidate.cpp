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
inline void ClearField_14140A980(ProtoString_1413B9650* pField, const ProtoString_1413B9650* pDefault)
{
    if (pField != pDefault)
        pField->Clear();
}

// The child message: one string and one scalar.
struct Child_14140A980
{
    const void* pVtbl;                  // 0x00
    ProtoString_1413B9650 tUnknownFields;    // 0x08
    char aUnknown18[0x18];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_1413B9650* pName;            // 0x38
    long long nValue;                   // 0x40

    void Clear(const ProtoString_1413B9650* pDefault)
    {
        unsigned nBits = nHasBits;
        if (nBits & 3)
        {
            if (nBits & 1)
                ClearField_14140A980(pName, pDefault);
            nValue = 0;
        }
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknownFields.Clear();
    }
};

// A protobuf message with a string, a child message and two scalars.
struct Msg_14140A980
{
    const void* pVtbl;                  // 0x00
    ProtoString_1413B9650 tUnknownFields;    // 0x08
    char aUnknown18[0x18];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    long long nFirst;                   // 0x38
    ProtoString_1413B9650* pText;            // 0x40
    Child_14140A980* pChild;            // 0x48
    int nSecond;                        // 0x50
};

// Resets every field that is set, then the presence bits and the unknown fields.
// 0x000000014140A980
void sub_000000014140A980(Msg_14140A980* pThis)
{
    if (pThis->nHasBits & 0xF)
    {
        const ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        pThis->nFirst = 0;
        pThis->nSecond = 0;
        if ((unsigned char)(pThis->nHasBits >> 2) & 1)
            ClearField_14140A980(pThis->pText, pDefault);
        if ((unsigned char)(pThis->nHasBits >> 3) & 1 && pThis->pChild)
            pThis->pChild->Clear(pDefault);
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    pThis->tUnknownFields.Clear();
}
