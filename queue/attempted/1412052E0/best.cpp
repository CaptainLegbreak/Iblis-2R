// Clears the message: its sub-message and string when set, its presence bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_1412052E0
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern String_1412052E0* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_1412052E0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412052E0
{
    UnknownField_1412052E0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412052E0
{
    UnknownFields_1412052E0* pFields;

    void Clear()
    {
        if (pFields)
        {
            for (int i = 0; i < pFields->nSize; i++)
                pFields->pData[i].Delete();
            pFields->nSize = 0;
        }
    }
};

struct Sub_1412052E0
{
    void Clear();   // 0x0000000140754770
};

struct Message_1412052E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412052E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Sub_1412052E0* pSub;                    // 0x18
    String_1412052E0* pName;                // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412052E0
void Message_1412052E0::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0))
        {
            if (pSub)
                pSub->Clear();
        }
        if (HasBit(1))
        {
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
