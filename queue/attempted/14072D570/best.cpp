extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14072D570
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14072D570* pField);   // 0x0000000140A7D770

struct UnknownSet_14072D570
{
    UnknownField_14072D570* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

// The unknown-field set's Clear, inlined.
inline void ClearUnknown_14072D570(UnknownSet_14072D570*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct String_14072D570
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern String_14072D570* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_14072D570
{
    void* pVtbl;                         // 0x00
    UnknownSet_14072D570* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    long long nValue;                    // 0x18
    String_14072D570* pName;             // 0x20

    bool HasBit(int nIndex) const
    {
        return ((aHasBits[nIndex / 32] >> (nIndex % 32)) & 1) != 0;
    }
};

// Clears a generated message: its number, its name unless it is the shared empty name, its presence bits and its
// unknown fields.
// 0x000000014072D570
void sub_000000014072D570(Message_14072D570* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        pThis->nValue = 0;
        if (pThis->HasBit(1) && pThis->pName != g_0000000141DEAF58)
        {
            String_14072D570* pName = pThis->pName;
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_14072D570(pThis->pUnknown);
}
