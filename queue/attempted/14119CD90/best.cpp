// Clears the message: resets the scalar fields and the sub-message when any is set, drops the has-bits, then
// clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14119CD90
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_14119CD90* pField);   // 0x0000000140A7D770

struct UnknownSet_14119CD90
{
    UnknownField_14119CD90* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

struct SubMessage_14119CD90;
void sub_0000000140A98A80(SubMessage_14119CD90* pMessage);   // 0x0000000140A98A80

inline void ClearUnknown_14119CD90(UnknownSet_14119CD90*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_000000014119CD90
{
    void* pVtbl;                            // 0x00
    UnknownSet_14119CD90* pUnknown;         // 0x08
    unsigned int aHasBits[1];               // 0x10
    char unk0x14[0x04];
    SubMessage_14119CD90* pSub;             // 0x18
    long long n20;                          // 0x20
    long long n28;                          // 0x28
    long long n30;                          // 0x30
};

// 0x000000014119CD90
void sub_000000014119CD90(Message_000000014119CD90* pThis)
{
    if (pThis->aHasBits[0] & 7)
    {
        memset(&pThis->n20, 0, sizeof(pThis->n20));
        if ((pThis->aHasBits[0] & 1) && pThis->pSub)
            sub_0000000140A98A80(pThis->pSub);
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_14119CD90(pThis->pUnknown);
}
