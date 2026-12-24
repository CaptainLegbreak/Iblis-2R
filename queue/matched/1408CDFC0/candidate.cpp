// Pops the last entry of a pointer stack: resets the entry's fields to their empty values (ids to the invalid id),
// then drops the count. Does nothing when the stack is empty.
extern int g_0000000141C48F60;   // 0x0000000141C48F60

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Flags_1408CDFC0
{
    char c0;                   // 0x00
    unsigned char bA : 1;      // 0x01 bit 0
    unsigned char bB : 1;      // 0x01 bit 1
    unsigned char nRest : 6;

    Flags_1408CDFC0()
    {
        bA = 0;
        bB = 0;
        c0 = 0;
    }
};

struct Entry_1408CDFC0
{
    void* p00;                 // 0x00
    unsigned long long n08;    // 0x08
    int nId10;                 // 0x10
    int nId14;                 // 0x14
    int nId18;                 // 0x18
    char unk0x1C[0x28 - 0x1C];
    int n28;                   // 0x28
    char unk0x2C[0x30 - 0x2C];
    int n30;                   // 0x30
    Flags_1408CDFC0 tFlags;    // 0x34
    char b36;                  // 0x36
    char unk0x37;
    void* p38;                 // 0x38
    void* p40;                 // 0x40
    void* p48;                 // 0x48
    int nId50;                 // 0x50
    int nId54;                 // 0x54
    unsigned char bSet : 1;    // 0x58 bit 0
};

struct Stack_1408CDFC0
{
    unsigned int nCount;            // 0x00
    Entry_1408CDFC0** ppEntries;    // 0x08
};

// 0x00000001408CDFC0
void sub_00000001408CDFC0(Stack_1408CDFC0* pStack)
{
    if (pStack->nCount == 0)
        return;
    Entry_1408CDFC0* pEntry = pStack->ppEntries[pStack->nCount - 1];
    if (pEntry->n08 != 0)
    {
        pEntry->n08 = 0;
        pEntry->p00 = 0;
    }
    pEntry->nId10 = g_0000000141C48F60;
    pEntry->nId14 = g_0000000141C48F60;
    pEntry->nId18 = g_0000000141C48F60;
    pEntry->n28 = 0;
    pEntry->n30 = 0;
    pEntry->p38 = 0;
    pEntry->b36 = 0;
    pEntry->p40 = 0;
    pEntry->p48 = 0;
    new (&pEntry->tFlags) Flags_1408CDFC0();
    pEntry->bSet = 0;
    pEntry->nId50 = g_0000000141C48F60;
    pEntry->nId54 = g_0000000141C48F60;
    --pStack->nCount;
}
