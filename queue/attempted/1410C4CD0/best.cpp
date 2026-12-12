// 0x000000014061D0E0
void sub_000000014061D0E0(void* pMember, int nMode);

extern void* g_0000000142621E20;   // 0x0000000142621E20

struct sub_00000001410C4CD0_Object
{
    char pad0x00[0x08];
    char tMember[8];                        // 0x08
    void* pUnk10;                           // 0x10
    char pad0x18[0x2F];
    bool bUnk47;                            // 0x47
    void* pUnk48;                           // 0x48
    int nUnk50;                             // 0x50
    char pad0x54[0x04];
    bool bUnk58;                            // 0x58
    char pad0x59[0x07];
    void* pUnk60;                           // 0x60
    void* pUnk68;                           // 0x68
};

// 0x00000001410C4CD0
void sub_00000001410C4CD0(sub_00000001410C4CD0_Object* pThis)
{
    sub_00000001410C4CD0_Object* pSelf = pThis;
    sub_000000014061D0E0(&pSelf->tMember, 0);
    pThis->pUnk10 = nullptr;
    void* pDefault = g_0000000142621E20;
    pThis->pUnk48 = pDefault;
    pThis->bUnk47 = false;
    pThis->nUnk50 = 0;
    pThis->bUnk58 = false;
    pThis->pUnk60 = nullptr;
    pThis->pUnk68 = nullptr;
}
