extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_140714830
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_140714830* pField);   // 0x0000000140A7D770

struct UnknownSet_140714830
{
    UnknownField_140714830* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

// The unknown-field set's Clear, inlined.
inline void ClearUnknown_140714830(UnknownSet_140714830*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct String_140714830
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern String_140714830* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_140714830
{
    void* pVtbl;                         // 0x00
    UnknownSet_140714830* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    long long nValue0;                   // 0x18
    long long nValue1;                   // 0x20
    String_140714830* pName;             // 0x28

    bool HasBit(int nIndex) const
    {
        return ((aHasBits[nIndex / 32] >> (nIndex % 32)) & 1) != 0;
    }
};

// Clears a generated message: two numbers, a name unless it is the shared empty name, its presence bits and its
// unknown fields.
// 0x0000000140714830
void sub_0000000140714830(Message_140714830* pThis)
{
    if (pThis->aHasBits[0] & 7)
    {
        memset(&pThis->nValue0, 0, reinterpret_cast<char*>(&pThis->nValue1) - reinterpret_cast<char*>(&pThis->nValue0) + sizeof(pThis->nValue1));
        if (pThis->HasBit(2) && pThis->pName != g_0000000141DEAF58)
        {
            String_140714830* pName = pThis->pName;
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_140714830(pThis->pUnknown);
}
