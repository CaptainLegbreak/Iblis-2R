// Clears the message: empties the string field when it is set and not the shared default, drops the has-bits,
// then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14074C810
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14074C810* pField);   // 0x0000000140A7D770

struct UnknownSet_14074C810
{
    UnknownField_14074C810* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct String_14074C810
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern String_14074C810* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearUnknown_14074C810(UnknownSet_14074C810*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_000000014074C810
{
    void* pVtbl;                         // 0x00
    UnknownSet_14074C810* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    String_14074C810* pName;             // 0x18
};

// 0x000000014074C810
void sub_000000014074C810(Message_000000014074C810* pThis)
{
    if ((pThis->aHasBits[0] & 1) && pThis->pName != g_0000000141DEAF58)
    {
        String_14074C810* pName = pThis->pName;
        pName->pData[0] = 0;
        pName->nSize = 0;
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_14074C810(pThis->pUnknown);
}
