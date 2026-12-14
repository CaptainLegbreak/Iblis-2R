struct Target_140459340
{
    char aData[0x8];
};

void sub_0000000140459340(Target_140459340* pTarget, void* p2, int n3, void* p4, void* p5, void* p6, int n7, int n8, int n9, int n10, void* p11);   // 0x0000000140459340

struct Owner_140459BE0
{
    void* pUnk00;                           // 0x00
    Target_140459340 tTarget;               // 0x08
};

// Forwards the referenced arguments by value to 0x140459340 on the member at 0x08 (the tenth is passed through).
// 0x0000000140459BE0
void sub_0000000140459BE0(Owner_140459BE0* pOwner, void* const& p2, const int& n3, void* const& p4, void* const& p5, void* const& p6, const int& n7, const int& n8, const int& n9, int n10, void* const& p11)
{
    void* v11 = p11;
    int v9 = n9;
    int v8 = n8;
    int v7 = n7;
    void* v6 = p6;
    void* v5 = p5;
    sub_0000000140459340(&pOwner->tTarget, p2, n3, p4, v5, v6, v7, v8, v9, n10, v11);
}
