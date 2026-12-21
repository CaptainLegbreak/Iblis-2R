struct State_0000000140FB0970
{
    char aUnk000[0x60 - 0x0];
    void* m060;               // 0x60
    void* m068;               // 0x68
    void* m070;               // 0x70
    int m078;                 // 0x78
    char aUnk07C[0xA0 - 0x7C];
    int m0A0;                 // 0xA0
    char aUnk0A4[0xB8 - 0xA4];
    int m0B8;                 // 0xB8
    char aUnk0BC[0xC0 - 0xBC];
    void* m0C0;               // 0xC0
    int m0C8;                 // 0xC8
    char aUnk0CC[0xD0 - 0xCC];
    void* m0D0;               // 0xD0
    int m0D8;                 // 0xD8
    char aUnk0DC[0xE0 - 0xDC];
    void* m0E0;               // 0xE0
    int m0E8;                 // 0xE8
    char aUnk0EC[0xF0 - 0xEC];
    void* m0F0;               // 0xF0
    int m0F8;                 // 0xF8
    char aUnk0FC[0x100 - 0xFC];
    void* m100;               // 0x100
    int m108;                 // 0x108
    char aUnk10C[0x110 - 0x10C];
    void* m110;               // 0x110
    int m118;                 // 0x118
    char aUnk11C[0x120 - 0x11C];
    void* m120;               // 0x120
    int m128;                 // 0x128
    char aUnk12C[0x130 - 0x12C];
    void* m130;               // 0x130
    int m138;                 // 0x138
    char aUnk13C[0x140 - 0x13C];
    void* m140;               // 0x140
    int m148;                 // 0x148
    char aUnk14C[0x150 - 0x14C];
    void* m150;               // 0x150
    void* m158;               // 0x158
    void* m160;               // 0x160
    void* m168;               // 0x168
    char aUnk170[0x198 - 0x170];
    bool m198;                // 0x198
};

struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// Resets the state's counters and pointers, then runs the follow-up reset.
// 0x0000000140FB0970
void sub_0000000140FB0970(State_0000000140FB0970* pThis)
{
    pThis->m198 = false;
    pThis->m060 = nullptr;
    pThis->m068 = nullptr;
    pThis->m070 = nullptr;
    pThis->m078 = 0;
    pThis->m0A0 = 0;
    pThis->m0B8 = 0;
    pThis->m0C0 = nullptr;
    pThis->m0C8 = 0;
    pThis->m120 = nullptr;
    pThis->m128 = 0;
    pThis->m130 = nullptr;
    pThis->m138 = 0;
    pThis->m140 = nullptr;
    pThis->m148 = 0;
    pThis->m0D0 = nullptr;
    pThis->m0D8 = 0;
    pThis->m0E0 = nullptr;
    pThis->m0E8 = 0;
    pThis->m0F0 = nullptr;
    pThis->m0F8 = 0;
    pThis->m100 = nullptr;
    pThis->m108 = 0;
    pThis->m110 = nullptr;
    pThis->m118 = 0;
    pThis->m150 = nullptr;
    pThis->m158 = nullptr;
    pThis->m160 = nullptr;
    pThis->m168 = nullptr;
    sub_0000000140F0A5F0(reinterpret_cast<Object_140F0A5F0*>(pThis));
}
