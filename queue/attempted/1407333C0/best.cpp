struct Pair_1407333C0
{
    int nA;
    int nB;
};

void sub_0000000140713320(void* pThis);   // 0x0000000140713320
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Object_1407333C0
{
    char aUnk00[0x10];
    float fState;                           // 0x10
    Pair_1407333C0 tA;                      // 0x14
    int nA2;                                // 0x1C
    char aUnk20[0x30 - 0x20];
    void* pA;                               // 0x30
    void* pDefault;                         // 0x38
    void* pB;                               // 0x40
    char aUnk48[0x68 - 0x48];
    int nC;                                 // 0x68
    Pair_1407333C0 tD;                      // 0x6C
    int nD2;                                // 0x74
    void* pE;                               // 0x78
    void* pF;                               // 0x80
    void* pG;                               // 0x88
    int nH;                                 // 0x90
};

// 0x00000001407333C0
void sub_00000001407333C0(Object_1407333C0* pThis)
{
    sub_0000000140713320(pThis);
    pThis->pDefault = g_0000000141DEAF58;
    pThis->tA = Pair_1407333C0{};
    pThis->nA2 = 0;
    pThis->pA = nullptr;
    pThis->pB = nullptr;
    pThis->nC = 0;
    pThis->tD = Pair_1407333C0{};
    pThis->nD2 = 0;
    pThis->pE = nullptr;
    pThis->pF = nullptr;
    pThis->pG = nullptr;
    pThis->nH = 0;
    pThis->fState = 0.0f;
}
