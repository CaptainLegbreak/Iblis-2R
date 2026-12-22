// iblis: std:c++17
// Fills three 24-entry float tables with their defaults: the first all zero, the next two with 35 and 0.5 in their first twelve entries and zero in the rest.
struct Defaults_1400EA590
{
    void* p00; void* p08; void* p10; void* p18; void* p20; void* p28;
    void* p30; void* p38; void* p40; void* p48; void* p50; void* p58;
    float fA[24];    // 0x60
    float fB[24];    // 0xC0
};

// 0x00000001400EA590
void sub_00000001400EA590(void* pUnused, Defaults_1400EA590* pOut)
{
    pOut->p00 = nullptr; pOut->p08 = nullptr; pOut->p10 = nullptr; pOut->p18 = nullptr;
    pOut->p20 = nullptr; pOut->p28 = nullptr; pOut->p30 = nullptr; pOut->p38 = nullptr;
    pOut->p40 = nullptr; pOut->p48 = nullptr; pOut->p50 = nullptr; pOut->p58 = nullptr;
    pOut->fA[0] = 35.0f;
    pOut->fA[1] = 35.0f;
    pOut->fA[2] = 35.0f;
    pOut->fA[3] = 35.0f;
    pOut->fA[4] = 35.0f;
    pOut->fA[5] = 35.0f;
    pOut->fA[6] = 35.0f;
    pOut->fA[7] = 35.0f;
    pOut->fA[8] = 35.0f;
    pOut->fA[9] = 35.0f;
    pOut->fA[10] = 35.0f;
    pOut->fA[11] = 35.0f;
    pOut->fA[12] = 0.0f;
    pOut->fA[13] = 0.0f;
    pOut->fA[14] = 0.0f;
    pOut->fA[15] = 0.0f;
    pOut->fA[16] = 0.0f;
    pOut->fA[17] = 0.0f;
    pOut->fA[18] = 0.0f;
    pOut->fA[19] = 0.0f;
    pOut->fA[20] = 0.0f;
    pOut->fA[21] = 0.0f;
    pOut->fA[22] = 0.0f;
    pOut->fA[23] = 0.0f;
    pOut->fB[0] = 0.5f;
    pOut->fB[1] = 0.5f;
    pOut->fB[2] = 0.5f;
    pOut->fB[3] = 0.5f;
    pOut->fB[4] = 0.5f;
    pOut->fB[5] = 0.5f;
    pOut->fB[6] = 0.5f;
    pOut->fB[7] = 0.5f;
    pOut->fB[8] = 0.5f;
    pOut->fB[9] = 0.5f;
    pOut->fB[10] = 0.5f;
    pOut->fB[11] = 0.5f;
    pOut->fB[12] = 0.0f;
    pOut->fB[13] = 0.0f;
    pOut->fB[14] = 0.0f;
    pOut->fB[15] = 0.0f;
    pOut->fB[16] = 0.0f;
    pOut->fB[17] = 0.0f;
    pOut->fB[18] = 0.0f;
    pOut->fB[19] = 0.0f;
    pOut->fB[20] = 0.0f;
    pOut->fB[21] = 0.0f;
    pOut->fB[22] = 0.0f;
    pOut->fB[23] = 0.0f;
}
