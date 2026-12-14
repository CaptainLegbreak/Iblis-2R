// Clears the message: resets the scalar fields and the sub-message when any is set, drops the has-bits, then
// clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_140719330
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_140719330* pField);   // 0x0000000140A7D770

struct UnknownSet_140719330
{
    UnknownField_140719330* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct SubMessage_140719330;
void sub_0000000140748E70(SubMessage_140719330* pMessage);   // 0x0000000140748E70

inline void ClearUnknown_140719330(UnknownSet_140719330*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_0000000140719330
{
    void* pVtbl;                            // 0x00
    UnknownSet_140719330* pUnknown;         // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    SubMessage_140719330* pSub;             // 0x18
    long long n20;                          // 0x20
    long long n28;                          // 0x28
    long long n30;                          // 0x30
};

// 0x0000000140719330
void sub_0000000140719330(Message_0000000140719330* pThis)
{
    if (pThis->nHasBits & 0xF)
    {
        memset(&pThis->n20, 0, reinterpret_cast<char*>(&pThis->n30) - reinterpret_cast<char*>(&pThis->n20) + sizeof(pThis->n30));
        if ((pThis->nHasBits & 1) && pThis->pSub)
            sub_0000000140748E70(pThis->pSub);
    }
    pThis->nHasBits = 0;
    ClearUnknown_140719330(pThis->pUnknown);
}
