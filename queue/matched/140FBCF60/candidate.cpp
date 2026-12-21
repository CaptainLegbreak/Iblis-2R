struct Object_140FBCF60
{
    void* m0;                     // 0x0
    void* m8;                     // 0x8
    void* m10;                    // 0x10
    void* m18;                    // 0x18
    void* m20;                    // 0x20
    void* m28;                    // 0x28
    void* m30;                    // 0x30
    void* m38;                    // 0x38
    void* m40;                    // 0x40
    void* m48;                    // 0x48
    bool m50;                     // 0x50
    char pad51[0x3];
    int m54;                      // 0x54
    void* m58;                    // 0x58
    void* m60;                    // 0x60
    void* m68;                    // 0x68
    void* m70;                    // 0x70
    int m78;                      // 0x78
    char pad7C[0x4];
    int m80;                      // 0x80
    char pad84[0x4];
    int m88;                      // 0x88
    char pad8C[0x4];
    void* m90;                    // 0x90
    void* m98;                    // 0x98
    void* mA0;                    // 0xA0
    void* mA8;                    // 0xA8
    void* mB0;                    // 0xB0
    void* mB8;                    // 0xB8
    void* mC0;                    // 0xC0
    void* mC8;                    // 0xC8
    void* mD0;                    // 0xD0
    void* mD8;                    // 0xD8
    void* mE0;                    // 0xE0
    bool mE8;                     // 0xE8
    char padE9[0x7];
    void* mF0;                    // 0xF0
    float mF8;                    // 0xF8
    char padFC[0x4];
    void* m100;                   // 0x100
    bool m108;                    // 0x108
    char pad109[0x7];
    void* m110;                   // 0x110
    int m118;                     // 0x118
    int m11C;                     // 0x11C
    int m120;                     // 0x120
    int m124;                     // 0x124
};

// Constructor: clears every field, with -1 at 0x80, a flag set at 0xE8, a scale of 1 at 0xF8 and 5 at 0x11C.
// 0x0000000140FBCF60
Object_140FBCF60* sub_0000000140FBCF60(Object_140FBCF60* pThis)
{
    pThis->m0 = nullptr;
    pThis->m8 = nullptr;
    pThis->m10 = nullptr;
    pThis->m18 = nullptr;
    pThis->m20 = nullptr;
    pThis->m28 = nullptr;
    pThis->m30 = nullptr;
    pThis->m38 = nullptr;
    pThis->m40 = nullptr;
    pThis->m48 = nullptr;
    pThis->m50 = false;
    pThis->m54 = 0;
    pThis->m58 = nullptr;
    pThis->m60 = nullptr;
    pThis->m68 = nullptr;
    pThis->m70 = nullptr;
    pThis->m78 = 0;
    pThis->m80 = -1;
    pThis->m88 = 0;
    pThis->m90 = nullptr;
    pThis->m98 = nullptr;
    pThis->mA0 = nullptr;
    pThis->mA8 = nullptr;
    pThis->mB0 = nullptr;
    pThis->mB8 = nullptr;
    pThis->mC0 = nullptr;
    pThis->mC8 = nullptr;
    pThis->mD0 = nullptr;
    pThis->mD8 = nullptr;
    pThis->mE0 = nullptr;
    pThis->mE8 = true;
    pThis->mF0 = nullptr;
    pThis->mF8 = 1.0f;
    pThis->m100 = nullptr;
    pThis->m108 = false;
    pThis->m110 = nullptr;
    pThis->m118 = 0;
    pThis->m11C = 5;
    pThis->m120 = 0;
    pThis->m124 = 0;
    return pThis;
}
