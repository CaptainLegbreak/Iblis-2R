// Clears the message: zeroes the first group of scalar fields when any of them is set, then the second group,
// drops the has-bits and clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14075DD90
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14075DD90* pField);   // 0x0000000140A7D770

struct UnknownSet_14075DD90
{
    UnknownField_14075DD90* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

inline void ClearUnknown_14075DD90(UnknownSet_14075DD90*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_000000014075DD90
{
    void* pVtbl;                         // 0x00
    UnknownSet_14075DD90* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    long long n18;                       // 0x18
    int n20;                             // 0x20
    bool b24;                            // 0x24
};

// 0x000000014075DD90
void sub_000000014075DD90(Message_000000014075DD90* pThis)
{
    if (pThis->aHasBits[0] & 0xFF)
        memset(&pThis->n18, 0, sizeof(pThis->n18));
    if (pThis->aHasBits[0] & 0x1F00)
    {
        memset(&pThis->n20, 0, reinterpret_cast<char*>(&pThis->b24) - reinterpret_cast<char*>(&pThis->n20) + sizeof(pThis->b24));
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_14075DD90(pThis->pUnknown);
}
