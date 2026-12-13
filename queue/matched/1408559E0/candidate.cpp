struct Settings_1408559E0
{
    void* p00;                      // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    char pad_0020[0x10];            // 0x20
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50
    void* p58;                      // 0x58
    char pad_0060[0xC];             // 0x60
    short n6C;                      // 0x6C
    char pad_006E[0x2];             // 0x6E
    int n70;                        // 0x70
    int n74;                        // 0x74
    int n78;                        // 0x78
    char pad_007C[0x4];             // 0x7C
    long long n80;                  // 0x80
    char pad_0088[0x20];            // 0x88
    char nA8;                       // 0xA8
};

// 0x00000001408559E0
Settings_1408559E0* sub_00000001408559E0(Settings_1408559E0* pSettings)
{
    pSettings->p00 = nullptr;
    pSettings->p08 = nullptr;
    pSettings->p10 = nullptr;
    pSettings->p18 = nullptr;
    pSettings->p30 = nullptr;
    pSettings->p38 = nullptr;
    pSettings->p40 = nullptr;
    pSettings->p48 = nullptr;
    pSettings->p50 = nullptr;
    pSettings->p58 = nullptr;
    pSettings->n6C = 0;
    pSettings->n70 = -1;
    pSettings->n74 = 1;
    pSettings->n78 = 1;
    pSettings->n80 = 1;
    pSettings->nA8 = 15;
    return pSettings;
}
