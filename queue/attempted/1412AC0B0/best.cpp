// Clears the message: when either field is set, zeroes the value and clears the sub-message if it exists, drops the
// has-bits, then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_1412AC0B0
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_1412AC0B0* pField);   // 0x0000000140A7D770

struct UnknownSet_1412AC0B0
{
    UnknownField_1412AC0B0* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

void sub_000000014123FC90(void* pSub);   // 0x000000014123FC90

inline void ClearUnknown_1412AC0B0(UnknownSet_1412AC0B0*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_00000001412AC0B0
{
    void* pVtbl;                         // 0x00
    UnknownSet_1412AC0B0* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    long long n18;                       // 0x18
    void* pSub;                          // 0x20
};

// 0x00000001412AC0B0
void sub_00000001412AC0B0(Message_00000001412AC0B0* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        const bool bSub = (pThis->aHasBits[0] >> 1) & 1;
        pThis->n18 = 0;
        if (bSub && pThis->pSub)
            sub_000000014123FC90(pThis->pSub);
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_1412AC0B0(pThis->pUnknown);
}
