struct Part_140EDFD30
{
    char aData[0x10];
};

struct Object_140EDFD30
{
    char pad00[0x08];
    int n08;                                // 0x08
    char pad0C[0x20 - 0x0C];
    int n20;                                // 0x20
    char pad24[0x38 - 0x24];
    int n38;                                // 0x38
    char pad3C[0x50 - 0x3C];
    int n50;                                // 0x50
    char pad54[0x68 - 0x54];
    int n68;                                // 0x68
    char pad6C[0x78 - 0x6C];
    int n78;                                // 0x78
    char pad7C[0x89 - 0x7C];
    bool b89;                               // 0x89
    bool b8A;                               // 0x8A
    bool b8B;                               // 0x8B
    bool b8C;                               // 0x8C
    char pad8D[0x98 - 0x8D];
    int n98;                                // 0x98
    char pad9C[0xB8 - 0x9C];
    void* pB8;                              // 0xB8
    char padC0[0xC8 - 0xC0];
    int nC8;                                // 0xC8
    char padCC[0xE0 - 0xCC];
    int nE0;                                // 0xE0
    char padE4[0xF0 - 0xE4];
    int nF0;                                // 0xF0
    char padF4[0x100 - 0xF4];
    int n100;                               // 0x100
    char pad104[0x110 - 0x104];
    int n110;                               // 0x110
    char pad114[0x118 - 0x114];
    Part_140EDFD30 tPart;                   // 0x118
    void* p128;                             // 0x128
    void* p130;                             // 0x130
};

void sub_0000000140EE3750(Part_140EDFD30* pPart);   // 0x0000000140EE3750

// Resets the object's counters and flags; the part at 0x118 is reset by its own function.
// 0x0000000140EDFD30
void sub_0000000140EDFD30(Object_140EDFD30* pThis)
{
    pThis->n98 = 0;
    pThis->nC8 = 0;
    pThis->nE0 = 0;
    pThis->nF0 = 0;
    pThis->n100 = 0;
    sub_0000000140EE3750(&pThis->tPart);
    pThis->n110 = 0;
    pThis->p128 = 0;
    pThis->p130 = 0;
    pThis->b89 = false;
    pThis->b8A = false;
    pThis->b8B = true;
    pThis->b8C = false;
    pThis->pB8 = 0;
    pThis->n08 = 0;
    pThis->n20 = 0;
    pThis->n50 = 0;
    pThis->n38 = 0;
    pThis->n78 = 0;
    pThis->n68 = 0;
}
