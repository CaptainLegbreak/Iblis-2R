struct Desc_140F8F6B0
{
    Desc_140F8F6B0() : p00(nullptr), n08(0), nMode(0) {}
    void* p00;          // 0x00
    unsigned int n08;   // 0x08
    int nMode;          // 0x0C
};

void* sub_0000000140F91F30(void* pA, void* pB, void* pC, void* pD, Desc_140F8F6B0* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F91F30

// Calls the default mode with an empty descriptor.
// 0x0000000140F8F610
void* sub_0000000140F8F610(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG)
{
    Desc_140F8F6B0 tDesc;
    return sub_0000000140F91F30(pA, pB, pC, pD, &tDesc, pE, nF, pG);
}
