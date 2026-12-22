struct Desc_141013980
{
    Desc_141013980() : p00(nullptr), n08(0), nMode(0) {}
    void* p00;          // 0x00
    unsigned int n08;   // 0x08
    int nMode;          // 0x0C
};

void* sub_0000000141016200(void* pA, void* pB, void* pC, void* pD, Desc_141013980* pDesc, void* pE, int nF, void* pG);   // 0x0000000141016200

// Calls the default mode with an empty descriptor.
// 0x00000001410138E0
void* sub_00000001410138E0(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG)
{
    Desc_141013980 tDesc;
    return sub_0000000141016200(pA, pB, pC, pD, &tDesc, pE, nF, pG);
}
