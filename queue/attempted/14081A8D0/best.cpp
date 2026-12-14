// Clears the message: empties the string field when it is set and not the shared default and resets the flag, drops the has-bits,
// then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14081A8D0
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14081A8D0* pField);   // 0x0000000140A7D770

struct UnknownSet_14081A8D0
{
    UnknownField_14081A8D0* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct String_14081A8D0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern String_14081A8D0* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearUnknown_14081A8D0(UnknownSet_14081A8D0*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_000000014081A8D0;
inline void Tail_14081A8D0(Message_000000014081A8D0* const& rpThis);

struct Message_000000014081A8D0
{
    void* pVtbl;                         // 0x00
    UnknownSet_14081A8D0* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    String_14081A8D0* pName;             // 0x18
    bool b20;                            // 0x20
};

inline void Tail_14081A8D0(Message_000000014081A8D0* const& rpThis)
{
    ClearUnknown_14081A8D0(rpThis->pUnknown);
}

// 0x000000014081A8D0
void sub_000000014081A8D0(Message_000000014081A8D0* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        if ((pThis->aHasBits[0] & 1) && pThis->pName != g_0000000141DEAF58)
        {
            String_14081A8D0* pName = pThis->pName;
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
        pThis->b20 = false;
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    Tail_14081A8D0(pThis);
}
