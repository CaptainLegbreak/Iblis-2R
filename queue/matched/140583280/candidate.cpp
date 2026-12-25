#include <string.h>
struct Part_140583280
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* a20[0x12];                         // 0x20
    void* pB0;                              // 0xB0
    void* pB8;                              // 0xB8
    void* pC0;                              // 0xC0
    char aC8[0xE4];                         // 0xC8
    bool b1AC;                              // 0x1AC
    int a1B0[0xC];                        // 0x1B0
    int n1E0;                               // 0x1E0
    bool b1E4;                              // 0x1E4

    Part_140583280* sub_0000000140583280();
};

// 0x0000000140583280
Part_140583280* Part_140583280::sub_0000000140583280()
{
    p00 = nullptr;
    p08 = nullptr;
    p10 = nullptr;
    p18 = nullptr;
    memset(a20, 0, sizeof(a20));
    pB0 = nullptr;
    pB8 = nullptr;
    pC0 = nullptr;
    memset(aC8, 0, sizeof(aC8));
    memset(a1B0, 0, sizeof(a1B0));
    b1AC = false;
    n1E0 = 0;
    b1E4 = false;
    return this;
}
