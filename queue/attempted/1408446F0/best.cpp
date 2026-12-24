extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
extern char g_0000000141C1D818[];   // 0x0000000141C1D818

void sub_00000001409A3300(void* a1, int a2, void* a3);   // 0x00000001409A3300
void sub_000000014088FB00(void* pPool, void* pObject);   // 0x000000014088FB00
void sub_00000001409143E0(void* pObject);                // 0x00000001409143E0
void sub_00000001407E4300(void* pObject);                // 0x00000001407E4300

struct Part_00000001408446F0
{
    char unk0x00[0x268];

    void Reset() { sub_00000001409143E0(this); }
};

struct Owner_00000001408446F0
{
    char unk0x000[0x5C0];
    void* pPooled;                          // 0x5C0
    void* pRegistered;                      // 0x5C8
    Part_00000001408446F0 partA;            // 0x5D0
    Part_00000001408446F0 partB;            // 0x838

};

// Unregisters and releases the pooled object if registered, then destroys both parts.
// 0x00000001408446F0
void sub_00000001408446F0(Owner_00000001408446F0* pOwner)
{
    void* pReg = pOwner->pRegistered;
    Part_00000001408446F0* pPartB = &pOwner->partB;
    if (pReg)
    {
        sub_00000001409A3300(g_0000000141C1D818, 0x13, pReg);
        sub_000000014088FB00(g_0000000141C1C7A8, pOwner->pPooled);
        pOwner->pPooled = nullptr;
        Part_00000001408446F0* pPartA = &pOwner->partA;
        pPartA->Reset();
        pPartB->Reset();
        sub_00000001407E4300(pPartB);
        sub_00000001407E4300(pPartA);
        return;
    }
    sub_00000001407E4300(pPartB);
    sub_00000001407E4300(&pOwner->partA);
}
