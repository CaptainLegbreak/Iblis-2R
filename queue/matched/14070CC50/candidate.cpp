struct Step_14070CC50
{
    void** ppValue;   // 0x00
    void* pResult;    // 0x08
};

void* sub_000000014070E610(void* p1, void* p2, void* p3, void** ppValue);   // 0x000000014070E610
void sub_000000014070CCA0(Step_14070CC50* pStep);   // 0x000000014070CCA0
void sub_000000014070D020(Step_14070CC50* pStep);   // 0x000000014070D020
void sub_000000014070D3A0(Step_14070CC50* pStep);   // 0x000000014070D3A0

// 0x000000014070CC50
void sub_000000014070CC50(void* p1, void* p2, void* p3, void** ppValue)
{
    void* pValue = *ppValue;
    Step_14070CC50 tStep;
    tStep.ppValue = ppValue;
    tStep.pResult = sub_000000014070E610(p1, p2, p3, &pValue);
    sub_000000014070CCA0(&tStep);
    sub_000000014070D020(&tStep);
    sub_000000014070D3A0(&tStep);
}
