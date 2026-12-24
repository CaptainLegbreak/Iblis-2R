#include <xmmintrin.h>
// Resets a block of the object: mode 5, three cleared 64-bit counters and a cleared flag; returns the object.
struct Obj1407E6010
{
    Obj1407E6010();   // 0x00000001407E6010

    char unk0x000[0xc8];
    int nMode;                  // +0xC8
    char unk0x0CC[0x44];
    bool bFlag;                 // +0x110
    char unk0x111[7];
    long long nFirst;           // +0x118
    long long nSecond;          // +0x120
    long long nThird;           // +0x128
};


struct Vec4_1407E5DC0
{
    __m128 v;
    Vec4_1407E5DC0() {}
    Vec4_1407E5DC0(float x, float y, float z, float w) : v(_mm_setr_ps(x, y, z, w)) {}
};
struct Matrix_1407E5DC0
{
    Vec4_1407E5DC0 a, b, c, d;
    Matrix_1407E5DC0()
    {
        a = Vec4_1407E5DC0(0.5f, 0.0f, 0.0f, 0.0f);
        b = Vec4_1407E5DC0(0.0f, -0.5f, 0.0f, 0.0f);
        c = Vec4_1407E5DC0(0.0f, 0.0f, 1.0f, 0.0f);
        d = Vec4_1407E5DC0(0.5f, 0.5f, 0.0f, 1.0f);
    }
};
struct State_1407E5DC0
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    char unk20[0x10];
    void* p30 = nullptr;                    // 0x30
    void* p38 = nullptr;                    // 0x38
    void* p40 = nullptr;                    // 0x40
    void* p48 = nullptr;                    // 0x48
    void* p50 = nullptr;                    // 0x50
    void* p58 = nullptr;                    // 0x58
    char unk60[0xC];
    bool b6C = false;                       // 0x6C
    bool b6D = false;                       // 0x6D
    int n70 = -1;                           // 0x70
    int n74 = 1;                            // 0x74
    int n78 = 1;                            // 0x78
    unsigned long long n80 = 1;             // 0x80
    char unk88[0x20];
    unsigned char nA8 = 15;                 // 0xA8
    char unkA9[7];
};
struct Node_1407E5DC0
{
    Node_1407E5DC0* pPrevious;
    Node_1407E5DC0* pNext;
    Node_1407E5DC0() { pPrevious = this; pNext = this; }
};
struct List_1407E5DC0
{
    Node_1407E5DC0 tHead;                   // 0x00
    unsigned long long nSize = 0;           // 0x10
};
struct Map_1407E5DC0
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    Map_1407E5DC0() : nBuckets(8) { nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Obj1407E5DC0
{
    Obj1407E6010 aFirst[4];                 // 0x000
    int n4C0 = 0;                           // 0x4C0
    State_1407E5DC0 tFirst;                 // 0x4C8
    void* p578 = nullptr;                   // 0x578
    char unk580[0x10];
    Matrix_1407E5DC0 tMatrix;   // 0x590
    State_1407E5DC0 tSecond;                // 0x5D0
    List_1407E5DC0 tList;                   // 0x680
    Map_1407E5DC0 tMap;                     // 0x698
    char unk6B8[8];
    Obj1407E6010 tLast;                     // 0x6C0
    int n7F0 = 0;                           // 0x7F0

    Obj1407E5DC0();
};

// 0x00000001407E5DC0
Obj1407E5DC0::Obj1407E5DC0()
{
}
