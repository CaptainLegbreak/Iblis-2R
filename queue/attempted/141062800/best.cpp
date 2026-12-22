struct Buffers_141062800
{
    char pad00[0x18];
    int n18;                                // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
};

struct Setup_141062800
{
    int n00;
    int n04;
    int n08;
    int n0C;
    float f10;
    float f14;
    float f18;
};

struct Pulse_141062800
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

struct Effect_141062800;
void sub_0000000141063470(Effect_141062800* pThis, Setup_141062800 tSetup);   // 0x0000000141063470
void sub_0000000141062730(Effect_141062800* pThis);   // 0x0000000141062730
void sub_0000000141062910(Effect_141062800* pThis);   // 0x0000000141062910
void sub_0000000141062E90(Effect_141062800* pThis);   // 0x0000000141062E90
void sub_0000000141062C80(Effect_141062800* pThis, Pulse_141062800 tPulse);   // 0x0000000141062C80

struct Effect_141062800
{
    char pad000[0x70];
    float f70;                              // 0x70
    float f74;                              // 0x74
    char pad078[0x150 - 0x78];
    Buffers_141062800* pBuffers;            // 0x150
};

// 0x0000000141062800
void sub_0000000141062800(Effect_141062800* pThis, bool bPulse, bool bSetup)
{
    Buffers_141062800* pBuffers = pThis->pBuffers;
    if (!(pBuffers && pBuffers->n28 && pBuffers->n18 && pBuffers->p30 && pBuffers->p20) && bSetup)
    {
        Setup_141062800 tSetup;
        tSetup.n00 = 0;
        tSetup.n04 = 15;
        tSetup.n08 = 32;
        tSetup.n0C = 30;
        tSetup.f10 = 1e-15f;
        tSetup.f14 = 0.05f;
        tSetup.f18 = 1.0f;
        sub_0000000141063470(pThis, tSetup);
    }
    if (pThis->f70 < 0.0f || pThis->f74 < 0.0f)
        sub_0000000141062730(pThis);
    if (bPulse)
    {
        sub_0000000141062910(pThis);
        sub_0000000141062E90(pThis);
        Pulse_141062800 tPulse;
        tPulse.n00 = 10;
        tPulse.n04 = 4;
        tPulse.f08 = 5.0f;
        tPulse.f0C = 0.75f;
        tPulse.f10 = 11.0f;
        tPulse.f14 = 32.0f;
        tPulse.f18 = 0.3f;
        tPulse.b1C = true;
        sub_0000000141062C80(pThis, tPulse);
    }
}
