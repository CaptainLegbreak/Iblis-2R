struct Step_14069CF50
{
    void** ppValue;   // 0x00
    void* pResult;    // 0x08
};

void* sub_000000014069E910(void* p1, void* p2, void* p3, void** ppValue);   // 0x000000014069E910
void sub_000000014069CFA0(Step_14069CF50* pStep);   // 0x000000014069CFA0
void sub_000000014069D320(Step_14069CF50* pStep);   // 0x000000014069D320
void sub_000000014069D6A0(Step_14069CF50* pStep);   // 0x000000014069D6A0

// 0x000000014069CF50
void sub_000000014069CF50(void* p1, void* p2, void* p3, void** ppValue)
{
    void* pValue = *ppValue;
    Step_14069CF50 tStep;
    tStep.ppValue = ppValue;
    tStep.pResult = sub_000000014069E910(p1, p2, p3, &pValue);
    sub_000000014069CFA0(&tStep);
    sub_000000014069D320(&tStep);
    sub_000000014069D6A0(&tStep);
}
