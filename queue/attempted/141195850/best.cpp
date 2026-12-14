// Clears the message: resets the scalar fields and the sub-message when any is set, drops the has-bits, then
// clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_141195850
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_141195850* pField);   // 0x0000000140A7D770

struct UnknownSet_141195850
{
    UnknownField_141195850* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct SubMessage_141195850;
void sub_0000000141179810(SubMessage_141195850* pMessage);   // 0x0000000141179810
struct Repeated_141195850;
void sub_00000001407245B0(Repeated_141195850* pField);   // 0x00000001407245B0

inline void ClearUnknown_141195850(UnknownSet_141195850*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_0000000141195850
{
    void* pVtbl;                            // 0x00
    UnknownSet_141195850* pUnknown;         // 0x08
    unsigned int aHasBits[1];               // 0x10
    char unk0x14[0x04];
    SubMessage_141195850* pSub;             // 0x18
    long long n20;                          // 0x20
    long long n28;                          // 0x28
    long long n30;                          // 0x30
    bool b38;                               // 0x38
};

// 0x0000000141195850
void sub_0000000141195850(Message_0000000141195850* pThis)
{
    if (pThis->aHasBits[0] & 5)
    {
        if ((pThis->aHasBits[0] & 1) && pThis->pSub)
            sub_0000000141179810(pThis->pSub);
        pThis->b38 = false;
    }
    sub_00000001407245B0(reinterpret_cast<Repeated_141195850*>(&pThis->n20));
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_141195850(pThis->pUnknown);
}
