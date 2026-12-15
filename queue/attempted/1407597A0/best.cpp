extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_1407597A0
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_1407597A0* pField);   // 0x0000000140A7D770

struct UnknownSet_1407597A0
{
    UnknownField_1407597A0* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearUnknown_1407597A0(UnknownSet_1407597A0*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

inline bool HasBit_1407597A0(const unsigned int* pBits, int nBit) { return (pBits[nBit / 32] >> (nBit % 32)) & 1; }

struct Message_1407597A0
{
    void* pVtbl;                         // 0x00
    UnknownSet_1407597A0* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    long long n18;                       // 0x18
    ProtoString_1413B9650* pName;        // 0x20
    int n28;                             // 0x28
};

inline void Tail_1407597A0(Message_1407597A0* const& rpThis)
{
    ClearUnknown_1407597A0(rpThis->pUnknown);
}

// Clears the message: zeroes the two scalar fields, empties the string field when it is set and not the
// shared default, drops the has-bits, then clears the unknown fields.
// 0x00000001407597A0
void sub_00000001407597A0(Message_1407597A0* pThis)
{
    unsigned int nCached = pThis->aHasBits[0];
    if (nCached & 7)
    {
        pThis->n28 = 0;
        pThis->n18 = 0;
        if (HasBit_1407597A0(&nCached, 2) && pThis->pName != g_0000000141DEAF58)
        {
            ProtoString_1413B9650* pName = pThis->pName;
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    Tail_1407597A0(pThis);
}
