extern char g_0000000141D0B978[];   // 0x0000000141D0B978
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8

void sub_0000000140A15F10(void* a1, int a2, void* a3);   // 0x0000000140A15F10
void sub_00000001409010A0(void* pPool, void* pObject);   // 0x00000001409010A0
void sub_0000000140986F80(void* pObject);                // 0x0000000140986F80
void sub_00000001408554B0(void* pObject);                // 0x00000001408554B0

struct Part_00000001408B5AF0
{
    char unk0x00[0x268];

    void Reset() { sub_0000000140986F80(this); }
};

struct Owner_00000001408B5AF0
{
    char unk0x000[0x5C0];
    void* pPooled;                          // 0x5C0
    void* pRegistered;                      // 0x5C8
    Part_00000001408B5AF0 partA;            // 0x5D0
    Part_00000001408B5AF0 partB;            // 0x838

};

// Unregisters and releases the pooled object if registered, then destroys both parts.
// 0x00000001408B5AF0
void sub_00000001408B5AF0(Owner_00000001408B5AF0* pOwner)
{
    void* pReg = pOwner->pRegistered;
    Part_00000001408B5AF0* pPartB = &pOwner->partB;
    if (pReg)
    {
        sub_0000000140A15F10(g_0000000141D0C9E8, 0x13, pReg);
        sub_00000001409010A0(g_0000000141D0B978, pOwner->pPooled);
        pOwner->pPooled = nullptr;
        Part_00000001408B5AF0* pPartA = &pOwner->partA;
        pPartA->Reset();
        pPartB->Reset();
        sub_00000001408554B0(pPartB);
        sub_00000001408554B0(pPartA);
        return;
    }
    sub_00000001408554B0(pPartB);
    sub_00000001408554B0(&pOwner->partA);
}
