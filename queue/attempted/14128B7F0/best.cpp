// Clears the message: when either field is set, zeroes the count and clears the sub-message if it exists, drops the
// has-bits, then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14128B7F0
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14128B7F0* pField);   // 0x0000000140A7D770

struct UnknownSet_14128B7F0
{
    UnknownField_14128B7F0* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

void sub_0000000141289B70(void* pSub);   // 0x0000000141289B70

inline void ClearUnknown_14128B7F0(UnknownSet_14128B7F0*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_000000014128B7F0
{
    void* pVtbl;                         // 0x00
    UnknownSet_14128B7F0* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    void* pSub;                          // 0x18
    int n20;                             // 0x20
};

// 0x000000014128B7F0
void sub_000000014128B7F0(Message_000000014128B7F0* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        const bool bSub = (pThis->aHasBits[0] >> 1) & 1;
        pThis->n20 = 0;
        if (bSub && pThis->pSub)
            sub_0000000141289B70(pThis->pSub);
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_14128B7F0(pThis->pUnknown);
}
