struct Desc_140F8F700
{
    Desc_140F8F700() : p00(nullptr), n08(0), nMode(0) {}
    void* p00;          // 0x00
    unsigned int n08;   // 0x08
    int nMode;          // 0x0C
};

void* sub_0000000140F92210(void* pA, void* pB, void* pC, void* pD, Desc_140F8F700* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F92210

// Calls the default mode with an empty descriptor.
// 0x0000000140F8F660
void* sub_0000000140F8F660(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG)
{
    Desc_140F8F700 tDesc;
    return sub_0000000140F92210(pA, pB, pC, pD, &tDesc, pE, nF, pG);
}
