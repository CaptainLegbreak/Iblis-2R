struct Buffers_140FDE530
{
    char pad00[0x18];
    int n18;                                // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
};

struct Setup_140FDE530
{
    int n00;
    int n04;
    int n08;
    int n0C;
    float f10;
    float f14;
    float f18;
};

struct Pulse_140FDE530
{
    int n00;
    int n04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    bool b1C;
};

struct Effect_140FDE530;
void sub_0000000140FDF1A0(Effect_140FDE530* pThis, Setup_140FDE530 tSetup);   // 0x0000000140FDF1A0
void sub_0000000140FDE460(Effect_140FDE530* pThis);   // 0x0000000140FDE460
void sub_0000000140FDE640(Effect_140FDE530* pThis);   // 0x0000000140FDE640
void sub_0000000140FDEBC0(Effect_140FDE530* pThis);   // 0x0000000140FDEBC0
void sub_0000000140FDE9B0(Effect_140FDE530* pThis, Pulse_140FDE530 tPulse);   // 0x0000000140FDE9B0

struct Effect_140FDE530
{
    char pad000[0x70];
    float f70;                              // 0x70
    float f74;                              // 0x74
    char pad078[0x150 - 0x78];
    Buffers_140FDE530* pBuffers;            // 0x150
};

// 0x0000000140FDE530
void sub_0000000140FDE530(Effect_140FDE530* pThis, bool bPulse, bool bSetup)
{
    Buffers_140FDE530* pBuffers = pThis->pBuffers;
    if (!(pBuffers && pBuffers->n28 && pBuffers->n18 && pBuffers->p30 && pBuffers->p20) && bSetup)
    {
        Setup_140FDE530 tSetup;
        tSetup.n00 = 0;
        tSetup.n04 = 15;
        tSetup.n08 = 32;
        tSetup.n0C = 30;
        tSetup.f10 = 1e-15f;
        tSetup.f14 = 0.05f;
        tSetup.f18 = 1.0f;
        sub_0000000140FDF1A0(pThis, tSetup);
    }
    if (pThis->f70 < 0.0f || pThis->f74 < 0.0f)
        sub_0000000140FDE460(pThis);
    if (bPulse)
    {
        sub_0000000140FDE640(pThis);
        sub_0000000140FDEBC0(pThis);
        Pulse_140FDE530 tPulse;
        tPulse.n00 = 10;
        tPulse.n04 = 4;
        tPulse.f08 = 5.0f;
        tPulse.f0C = 0.75f;
        tPulse.f10 = 11.0f;
        tPulse.f14 = 32.0f;
        tPulse.f18 = 0.3f;
        tPulse.b1C = true;
        sub_0000000140FDE9B0(pThis, tPulse);
    }
}
