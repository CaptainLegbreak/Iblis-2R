struct Deletable_141101190
{
    virtual void Destroy(int nFlags);
};

struct Text_141101190
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Owner_141101190
{
    char unk0x000[0x48];
    Deletable_141101190* pPending;          // 0x48
    char unk0x050[0x170 - 0x50];
    char tName[0x08];                       // 0x170
};

struct Owner_1410FFDD0;
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_00000001410FE430(Owner_141101190* pThis, void* pArg, Deletable_141101190** ppPending);   // 0x00000001410FE430

inline void HandOver_141101190(Owner_141101190* pThis, void* pArg)
{
    Deletable_141101190* pPending = pThis->pPending;
    pThis->pPending = nullptr;
    sub_00000001410FE430(pThis, pArg, &pPending);
    if (pPending)
        pPending->Destroy(1);
}

// Reports error 0x4B for an empty name; otherwise stores the name, hands the pending object over and deletes
// whatever is left of it.
// 0x0000000141101190
void sub_0000000141101190(Owner_141101190* pThis, void* pArg, const Text_141101190* pName)
{
    if (!pName->nLength)
    {
        sub_00000001410FFDD0((Owner_1410FFDD0*)pThis, 0x4B);
        return;
    }
    ((String_140035890*)(pThis->tName))->assign(pName->pText, pName->nLength);
    HandOver_141101190(pThis, pArg);
}
