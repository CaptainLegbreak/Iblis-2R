struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_140649500
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline Text_140649500() { sub_000000014005CDB0((String_1400357E0*)this, "", 0); }
};
struct Handle_140649500
{
    long long nId;                          // 0x00
    int nIndex;                             // 0x08

    Handle_140649500() : nId(-1), nIndex(-1) {}
};
struct Slot_140649500
{
    Handle_140649500 tHandle;               // 0x00

    Slot_140649500() {}
};
struct Vec2_140649500
{
    int x, y;
};
struct Color_140649500
{
    float r, g, b, a;

    Color_140649500() {}
    Color_140649500(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    void Set(float r_, float g_, float b_, float a_) { r = r_; g = g_; b = b_; a = a_; }
};

struct Base_140649500
{
    Base_140649500(void* pArg1, void* pArg2);   // 0x00000001405FD100
    virtual void Slot0();

    char pad008[0x948 - 0x008];
    Vec2_140649500 t948;                    // 0x948
    char pad950[0xA88 - 0x950];
};
extern const void* const g_0000000141658768[];   // 0x0000000141658768

struct Object_140649500 : Base_140649500
{
    void* pA88;                             // 0xA88
    long long nA90;                         // 0xA90
    int nA98;                               // 0xA98
    int nA9C;                               // 0xA9C
    long long nAA0;                         // 0xAA0
    int nAA8;                               // 0xAA8
    int nAAC;                               // 0xAAC
    long long nAB0;                         // 0xAB0
    int nAB8;                               // 0xAB8
    Text_140649500 tAC0;                    // 0xAC0
    Text_140649500 tAE8;                    // 0xAE8
    Text_140649500 tB10;                    // 0xB10
    Text_140649500 tB38;                    // 0xB38
    Text_140649500 tB60;                    // 0xB60
    Text_140649500 tB88;                    // 0xB88
    Color_140649500 tFirst;                 // 0xBB0
    Color_140649500 tSecond;                // 0xBC0

    Object_140649500(void* pArg1, void* pArg2);
    void Slot0() override;   // 0x0000000140649660
};

// 0x0000000140649500
Object_140649500::Object_140649500(void* pArg1, void* pArg2)
    : Base_140649500(pArg1, pArg2), pA88(nullptr), nA90(-1), nA98(-1), nA9C(0), nAA0(-1), nAA8(-1), nAAC(0), nAB0(-1), nAB8(-1)
{
    Vec2_140649500 tZero = { 0, 0 };
    t948 = tZero;
    tFirst.r = 1.0f;
    tFirst.g = 1.0f;
    tFirst.b = 1.0f;
    tFirst.a = 1.0f;
    tSecond.r = 1.0f;
    tSecond.g = 1.0f;
    tSecond.b = 1.0f;
    tSecond.a = 1.0f;
}
