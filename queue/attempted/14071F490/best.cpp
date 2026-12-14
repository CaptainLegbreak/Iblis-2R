// Clears the message: resets the scalar fields and the sub-message when any is set, drops the has-bits, then
// clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14071F490
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14071F490* pField);   // 0x0000000140A7D770

struct UnknownSet_14071F490
{
    UnknownField_14071F490* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct SubMessage_14071F490;
void sub_0000000140748E70(SubMessage_14071F490* pMessage);   // 0x0000000140748E70

inline void ClearUnknown_14071F490(UnknownSet_14071F490*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_000000014071F490
{
    void* pVtbl;                            // 0x00
    UnknownSet_14071F490* pUnknown;         // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    SubMessage_14071F490* pSub;             // 0x18
    long long n20;                          // 0x20
    long long n28;                          // 0x28
};

// 0x000000014071F490
void sub_000000014071F490(Message_000000014071F490* pThis)
{
    if (pThis->nHasBits & 7)
    {
        memset(&pThis->n20, 0, reinterpret_cast<char*>(&pThis->n28) - reinterpret_cast<char*>(&pThis->n20) + sizeof(pThis->n28));
        if ((pThis->nHasBits & 1) && pThis->pSub)
            sub_0000000140748E70(pThis->pSub);
    }
    pThis->nHasBits = 0;
    ClearUnknown_14071F490(pThis->pUnknown);
}
