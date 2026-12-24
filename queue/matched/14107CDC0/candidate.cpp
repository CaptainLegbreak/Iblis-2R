struct Deletable_14107CDC0
{
    virtual void Destroy(int nFlags);
};

struct Text_14107CDC0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Owner_14107CDC0
{
    char unk0x000[0x48];
    Deletable_14107CDC0* pPending;          // 0x48
    char unk0x050[0x170 - 0x50];
    char tName[0x08];                       // 0x170
};

struct Owner_14107B820;
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_0000000141079F90(Owner_14107CDC0* pThis, void* pArg, Deletable_14107CDC0** ppPending);   // 0x0000000141079F90

inline void HandOver_14107CDC0(Owner_14107CDC0* pThis, void* pArg)
{
    Deletable_14107CDC0* pPending = pThis->pPending;
    pThis->pPending = nullptr;
    sub_0000000141079F90(pThis, pArg, &pPending);
    if (pPending)
        pPending->Destroy(1);
}

// Reports error 0x4B for an empty name; otherwise stores the name, hands the pending object over and deletes
// whatever is left of it.
// 0x000000014107CDC0
void sub_000000014107CDC0(Owner_14107CDC0* pThis, void* pArg, const Text_14107CDC0* pName)
{
    if (!pName->nLength)
    {
        sub_000000014107B820((Owner_14107B820*)pThis, 0x4B);
        return;
    }
    ((String_1400357E0*)(pThis->tName))->assign(pName->pText, pName->nLength);
    HandOver_14107CDC0(pThis, pArg);
}
