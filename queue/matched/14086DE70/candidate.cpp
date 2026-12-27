// The Debug build's source for this function (Iblis-2R-Debug 0x142D391A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140335370 {
static __forceinline void* sub_0000000140335370(void* pValue)
{
    return pValue;
}

}
namespace dbg_140335D30 {
struct Object_140335D30;
struct Object_140335D30
{
    unsigned char* p00;                     // 0x00
    void* p08;                              // 0x08
    long long n10;                          // 0x10
    unsigned char n18;                      // 0x18
};

static __forceinline void sub_0000000140335D30(Object_140335D30* pArg1)
{
    pArg1->p08 = nullptr;
    pArg1->p00 = &pArg1->n18;
    pArg1->n10 = pArg1->n10 & 0x8000000000000000 | 0xF;
    pArg1->n10 |= (long long)0x8000000000000000;
    pArg1->p00[0] = 0;
}

}
namespace dbg_140339830 {
static __forceinline void* sub_0000000140335370(void* a0) { return (void*)dbg_140335370::sub_0000000140335370((void*)a0); }
static __forceinline void sub_0000000140335D30(void* a0) { dbg_140335D30::sub_0000000140335D30((dbg_140335D30::Object_140335D30*)a0); }

static __forceinline void* sub_0000000140339830(void* pArg1)
{
    sub_0000000140335370(pArg1);
    sub_0000000140335D30(pArg1);
    return pArg1;
}

}
namespace dbg_14033D410 {
struct Array_14033D410
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;
};

static __forceinline void sub_000000014033D410(Array_14033D410* pArray)
{
    pArray->nCapacity = 0x7F;
    pArray->bFixed = 1;
}

}
namespace dbg_140339760 {
static __forceinline void* sub_0000000140339830(void* a0) { return (void*)dbg_140339830::sub_0000000140339830((void*)a0); }
static __forceinline void sub_000000014033D410(void* a0) { dbg_14033D410::sub_000000014033D410((dbg_14033D410::Array_14033D410*)a0); }

static __forceinline void* sub_0000000140339760(void* pArg1)
{
    sub_0000000140339830(pArg1);
    sub_000000014033D410(pArg1);
    return pArg1;
}

}
namespace dbg_140361310 {
struct Object_140361310;
struct Object_140361310
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};

static __forceinline void sub_0000000140361310(Object_140361310* pArg1)
{
    pArg1->p10 = (void*)((long long)pArg1->p10 & 0x8000000000000000ULL | 154);
    pArg1->p10 = (void*)((long long)pArg1->p10 | 0x8000000000000000ULL);
}

}
namespace dbg_14052EE80 {
static __forceinline void* sub_0000000140339830(void* a0) { return (void*)dbg_140339830::sub_0000000140339830((void*)a0); }
static __forceinline void sub_0000000140361310(void* a0) { dbg_140361310::sub_0000000140361310((dbg_140361310::Object_140361310*)a0); }

static __forceinline void* sub_000000014052EE80(void* pArg1)
{
    sub_0000000140339830(pArg1);
    sub_0000000140361310(pArg1);
    return pArg1;
}

}
namespace dbg_14040FF40 {
struct Object_1404004A0;
struct Object_1404004A0
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};

static __forceinline void sub_000000014040FF40(Object_1404004A0* pArg1)
{
    pArg1->p10 = (void*)((long long)pArg1->p10 & 0x8000000000000000ULL | 16);
    pArg1->p10 = (void*)((long long)pArg1->p10 | 0x8000000000000000ULL);
}

}
namespace dbg_1408C1EA0 {
static __forceinline void* sub_0000000140339830(void* a0) { return (void*)dbg_140339830::sub_0000000140339830((void*)a0); }
static __forceinline void sub_000000014040FF40(void* a0) { dbg_14040FF40::sub_000000014040FF40((dbg_14040FF40::Object_1404004A0*)a0); }

static __forceinline void* sub_00000001408C1EA0(void* pArg1)
{
    sub_0000000140339830(pArg1);
    sub_000000014040FF40(pArg1);
    return pArg1;
}

}
namespace dbg_142D35970 {
static __forceinline void* sub_0000000142D35970(void* pValue)
{
    return pValue;
}

}
namespace dbg_142D442D0 {
struct Object_140335DD0;
struct Object_140335DD0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

static __forceinline void sub_0000000142D442D0(Object_140335DD0* pArg1)
{
    pArg1->p00 = 0;
    pArg1->p08 = 0;
    pArg1->p10 = (void*)((long long)pArg1->p10 & 0x8000000000000000ULL);
    pArg1->p10 = (void*)((long long)pArg1->p10 & 0x7FFFFFFFFFFFFFFFLL);
}

}
namespace dbg_142D376D0 {
static __forceinline void* sub_0000000142D35970(void* a0) { return (void*)dbg_142D35970::sub_0000000142D35970((void*)a0); }
static __forceinline void sub_0000000142D442D0(void* a0) { dbg_142D442D0::sub_0000000142D442D0((dbg_142D442D0::Object_140335DD0*)a0); }

static __forceinline void* sub_0000000142D376D0(void* pArg1)
{
    sub_0000000142D35970(pArg1);
    sub_0000000142D442D0(pArg1);
    return pArg1;
}

}
namespace dbg_142D43F50 {
struct Object_142D43E00;
struct Object_142D43E00
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    void* p10;                          // 0x10
    unsigned char n18;                  // 0x18
};

static __forceinline void sub_0000000142D43F50(Object_142D43E00* pArg1)
{
    pArg1->p00 = &pArg1->n18;
    pArg1->p10 = (void*)((long long)pArg1->p10 & 0x8000000000000000ULL | 24);
    pArg1->p10 = (void*)((long long)pArg1->p10 | 0x8000000000000000ULL);
}

}
namespace dbg_142D36500 {
static __forceinline void* sub_0000000142D376D0(void* a0) { return (void*)dbg_142D376D0::sub_0000000142D376D0((void*)a0); }
static __forceinline void sub_0000000142D43F50(void* a0) { dbg_142D43F50::sub_0000000142D43F50((dbg_142D43F50::Object_142D43E00*)a0); }

static __forceinline void* sub_0000000142D36500(void* pArg1)
{
    sub_0000000142D376D0(pArg1);
    sub_0000000142D43F50(pArg1);
    return pArg1;
}

}
struct Object_142D391A0;
struct Object_142D391A0
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x97];
    unsigned char n98;                      // 0x98
    char _unk0x99[0xB7];
    unsigned char n150;                     // 0x150
    char _unk0x151[0xB7];
    unsigned char n208;                     // 0x208
    char _unk0x209[0xB7];
    unsigned char n2C0;                     // 0x2C0
    char _unk0x2C1[0xB7];
    unsigned char n378;                     // 0x378
    char _unk0x379[0xBF];
    float f438;                             // 0x438
    float f43C;                             // 0x43C
    float f440;                             // 0x440
    float f444;                             // 0x444
    float f448;                             // 0x448
    float f44C;                             // 0x44C
    unsigned char n450;                     // 0x450
    char _unk0x451[0x3];
    float f454;                             // 0x454
    float f458;                             // 0x458
    char _unk0x45C[0x4];
    unsigned char n460;                     // 0x460
    char _unk0x461[0x1397];
    unsigned char n17F8;                    // 0x17F8
    char _unk0x17F9[0x2F];
    unsigned char n1828;                    // 0x1828
    char _unk0x1829[0x2F];
    float f1858;                            // 0x1858
    float f185C;                            // 0x185C
    float f1860;                            // 0x1860
    float f1864;                            // 0x1864
    float f1868;                            // 0x1868
    float f186C;                            // 0x186C
    float f1870;                            // 0x1870
    float f1874;                            // 0x1874
    float f1878;                            // 0x1878
    float f187C;                            // 0x187C
    float f1880;                            // 0x1880
    float f1884;                            // 0x1884
    float f1888;                            // 0x1888
    float f188C;                            // 0x188C
    float f1890;                            // 0x1890
    float f1894;                            // 0x1894
    float f1898;                            // 0x1898
    float f189C;                            // 0x189C
    float f18A0;                            // 0x18A0
    float f18A4;                            // 0x18A4
    float f18A8;                            // 0x18A8
    float f18AC;                            // 0x18AC
    float f18B0;                            // 0x18B0
    float f18B4;                            // 0x18B4
    float f18B8;                            // 0x18B8
    float f18BC;                            // 0x18BC
    float f18C0;                            // 0x18C0
    float f18C4;                            // 0x18C4
    float f18C8;                            // 0x18C8
    float f18CC;                            // 0x18CC
    float f18D0;                            // 0x18D0
    float f18D4;                            // 0x18D4
    float f18D8;                            // 0x18D8
    float f18DC;                            // 0x18DC
    float f18E0;                            // 0x18E0
    float f18E4;                            // 0x18E4
    float f18E8;                            // 0x18E8
    float f18EC;                            // 0x18EC
    float f18F0;                            // 0x18F0
    float f18F4;                            // 0x18F4
    float f18F8;                            // 0x18F8
    float f18FC;                            // 0x18FC
    float f1900;                            // 0x1900
    float f1904;                            // 0x1904
    float f1908;                            // 0x1908
    float f190C;                            // 0x190C
    float f1910;                            // 0x1910
    float f1914;                            // 0x1914
    float f1918;                            // 0x1918
    float f191C;                            // 0x191C
    int n1920;                              // 0x1920
    float f1924;                            // 0x1924
};

static __forceinline void* sub_0000000140339760(void* a0) { return (void*)dbg_140339760::sub_0000000140339760((void*)a0); }
static __forceinline void* sub_000000014052EE80(void* a0) { return (void*)dbg_14052EE80::sub_000000014052EE80((void*)a0); }
static __forceinline void* sub_00000001408C1EA0(void* a0) { return (void*)dbg_1408C1EA0::sub_00000001408C1EA0((void*)a0); }
static __forceinline void* sub_0000000142D36500(void* a0) { return (void*)dbg_142D36500::sub_0000000142D36500((void*)a0); }

// 0x000000014086DE70
void* sub_000000014086DE70(Object_142D391A0* pArg1)
{
    sub_0000000140339760(&pArg1->n00);
    sub_000000014052EE80(&pArg1->n98);
    sub_000000014052EE80(&pArg1->n150);
    sub_000000014052EE80(&pArg1->n208);
    sub_000000014052EE80(&pArg1->n2C0);
    sub_000000014052EE80(&pArg1->n378);
    pArg1->f438 = 0.5f;
    pArg1->f43C = 0.2f;
    pArg1->f440 = 0.2f;
    pArg1->f444 = 0.0f;
    pArg1->f448 = 0.0f;
    pArg1->f44C = 1.0f;
    pArg1->n450 = 0;
    pArg1->f454 = 1.0f;
    pArg1->f458 = 0.5f;
    sub_0000000142D36500(&pArg1->n460);
    sub_00000001408C1EA0(&pArg1->n17F8);
    sub_00000001408C1EA0(&pArg1->n1828);
    pArg1->f1858 = 0.0f;
    pArg1->f185C = 1.0f;
    pArg1->f1860 = 1.0f;
    pArg1->f1864 = 1.0f;
    pArg1->f1868 = 1.0f;
    pArg1->f186C = 1.0f;
    pArg1->f1870 = 1.0f;
    pArg1->f1874 = 1.0f;
    pArg1->f1878 = 1.0f;
    pArg1->f187C = 1.0f;
    pArg1->f1880 = 1.0f;
    pArg1->f1884 = 0.1f;
    pArg1->f1888 = 1.0f;
    pArg1->f188C = 1.0f;
    pArg1->f1890 = 1.0f;
    pArg1->f1894 = 1.0f;
    pArg1->f1898 = 1.0f;
    pArg1->f189C = 0.0f;
    pArg1->f18A0 = 0.0f;
    pArg1->f18A4 = 0.0f;
    pArg1->f18A8 = 1.0f;
    pArg1->f18AC = 1.0f;
    pArg1->f18B0 = 1.0f;
    pArg1->f18B4 = -0.4f;
    pArg1->f18B8 = 0.4f;
    pArg1->f18BC = 0.8f;
    pArg1->f18C0 = 0.9f;
    pArg1->f18C4 = 0.8f;
    pArg1->f18C8 = 0.9f;
    pArg1->f18CC = 0.5f;
    pArg1->f18D0 = 1.0f;
    pArg1->f18D4 = 1.0f;
    pArg1->f18D8 = 1.0f;
    pArg1->f18DC = 1.0f;
    pArg1->f18E0 = 1.2f;
    pArg1->f18E4 = 0.2f;
    pArg1->f18E8 = 0.5f;
    pArg1->f18EC = 1.0f;
    pArg1->f18F0 = 1.0f;
    pArg1->f18F4 = 1.0f;
    pArg1->f18F8 = 0.5f;
    pArg1->f18FC = 1.0f;
    pArg1->f1900 = 0.1f;
    pArg1->f1904 = 0.5f;
    pArg1->f1908 = 1.0f;
    pArg1->f190C = 1.0f;
    pArg1->f1910 = -0.3f;
    pArg1->f1914 = 0.5f;
    pArg1->f1918 = 0.01f;
    pArg1->f191C = 1.0f;
    pArg1->n1920 = 0;
    pArg1->f1924 = 1.0f;
    return pArg1;
}
