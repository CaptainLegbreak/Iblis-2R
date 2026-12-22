struct Desc_1410139D0
{
    Desc_1410139D0() : p00(nullptr), n08(0), nMode(0) {}
    void* p00;          // 0x00
    unsigned int n08;   // 0x08
    int nMode;          // 0x0C
};

void* sub_00000001410164E0(void* pA, void* pB, void* pC, void* pD, Desc_1410139D0* pDesc, void* pE, int nF, void* pG);   // 0x00000001410164E0

// Calls the default mode with an empty descriptor.
// 0x0000000141013930
void* sub_0000000141013930(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG)
{
    Desc_1410139D0 tDesc;
    return sub_00000001410164E0(pA, pB, pC, pD, &tDesc, pE, nF, pG);
}
