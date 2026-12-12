struct Node_14101CF10
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    void* p40;
    void* p48;
    int n50;
    int n54;

    Node_14101CF10(void* pA, void* pB, void* pC, void* pD, int nE, void* pF, void* pG);
};

// 0x000000014101CF10
Node_14101CF10::Node_14101CF10(void* pA, void* pB, void* pC, void* pD, int nE, void* pF, void* pG)
    : p00(nullptr), p08(nullptr), p10(nullptr), p18(pA), p20(pB), p28(pC), p30(pD), n38(nE), p40(pF), p48(pG), n50(0), n54(-1)
{
}
