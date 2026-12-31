// iblis: std:c++17
#include <xmmintrin.h>
typedef __m128 Vec4_1405B0E00;
static const __m128 g_0000000141576D10 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x0000000141576D10
static const __m128 g_0000000141576D50 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141576D50
struct Matrix_1407055B0
{
    __m128 aRows[3];
};
extern const Matrix_1407055B0 g_00000001415C3630;   // 0x00000001415C3630
extern void* g_000000014164F1C8[];   // 0x000000014164F1C8

// Where a body is: a place and a turn.
struct Pose_1405AF3B0
{
    __m128 vPlace;                          // 0x00
    __m128 vTurn;                           // 0x10

    Pose_1405AF3B0() { vTurn = g_0000000141576D10; vPlace = g_0000000141576D50; }
};
// How a body moves, before anything is known of it.
struct Body_1405B0E00
{
    Vec4_1405B0E00 v10 = _mm_setr_ps(0.0f, -10.0f, 0.0f, 0.0f);   // 0x10
    Pose_1405AF3B0 tPose;                   // 0x20
    short n40 = -1;                         // 0x40
    int n44 = 2; float n48 = 0.0f; float n4C = 0.0f;
    float f50 = 1.0f;                       // 0x50
    float f54 = 0.9f;                       // 0x54
    float f58 = 0.1f;                       // 0x58
    int n5C = 1;                            // 0x5C
    float f60 = 0.25f; float f64 = 1.0f; float f68 = 1.0f; float f6C = 0.0f;   // 0x60
    float f70 = 0.0f; float f74 = 1.0f; float f78 = 0.0f; float f7C = 0.0f;    // 0x70
    float f80 = 0.0f; float f84 = 0.0f; float f88 = 0.1f; float f8C = 0.0f;    // 0x80
    float f90 = 0.0f; float f94 = 0.7f; float f98 = 0.0f; float f9C = 1.0f;    // 0x90
    float fA0 = 1.0f / 60.0f;               // 0xA0
    bool bA4 = true;                        // 0xA4
    bool bA5 = false;                       // 0xA5
    int nA8 = 0;                            // 0xA8
};
struct Item_1405AF3B0
{
    __m128 a[3];
};
// An array that keeps its first eight elements in itself.
struct Items_1405AF3B0
{
    Item_1405AF3B0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says that the elements are kept inside
    __declspec(align(16)) char aInside[8 * sizeof(Item_1405AF3B0)];   // 0x20

    Items_1405AF3B0() { nSize = 0; pData = (Item_1405AF3B0*)aInside; nCapacity = 0x8000000000000008ull; }
};
// A body and what moves it, if anything.
struct Mover_1405AF3B0
{
    void* pMover;                           // 0x00
    Body_1405B0E00 tBody;                   // 0x10

    Mover_1405AF3B0() { pMover = nullptr; }
};
struct Object_1405AF3B0
{
    Mover_1405AF3B0 tMover;                 // 0x000
    Matrix_1407055B0 tPlace = g_00000001415C3630;   // 0x0B0
    Items_1405AF3B0 tItems;                 // 0x0E0
    bool b280 = false;                      // 0x280
    bool b281 = false;                      // 0x281
    bool b282 = true;                       // 0x282
    bool b283 = true;                       // 0x283
    int n284 = 1;                           // 0x284
    int n288 = 0;                           // 0x288
    bool b28C = true;                       // 0x28C
    void* p290 = nullptr;                   // 0x290
    float f298 = 5.0f;                      // 0x298
    void* p2A0 = nullptr;                   // 0x2A0
    void* p2A8 = nullptr;                   // 0x2A8
    void* p2B0 = nullptr;                   // 0x2B0
    void* p2B8 = nullptr;                   // 0x2B8
    int n2C0 = -1;                          // 0x2C0
    int n2C4 = -1;                          // 0x2C4
    int n2C8 = 0xFFFFF;                     // 0x2C8
    void* p2D0 = nullptr;                   // 0x2D0
    void* p2D8 = nullptr;                   // 0x2D8
    void* p2E0 = nullptr;                   // 0x2E0
    void* p2E8 = nullptr;                   // 0x2E8
    void* p2F0 = nullptr;                   // 0x2F0
    void* p2F8 = nullptr;                   // 0x2F8
    void* p300 = nullptr;                   // 0x300
    void* p308 = nullptr;                   // 0x308
    void* p310 = nullptr;                   // 0x310
    bool b318 = false;                      // 0x318
    int n31C = 0;                           // 0x31C
};
// An object with its reference counts in front.
struct Counted_1405AF3B0
{
    void** pVtable;                         // 0x000
    int nUses;                              // 0x008
    int nWeaks;                             // 0x00C
    Object_1405AF3B0 tObject;               // 0x010

    Counted_1405AF3B0();
};

// 0x00000001405AF3B0
Counted_1405AF3B0::Counted_1405AF3B0() : pVtable(g_000000014164F1C8), nUses(1), nWeaks(1), tObject()
{
}
