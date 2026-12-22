struct Vector4_140620470
{
    float x, y, z, w;
};

extern const Vector4_140620470 g_0000000141650EF0;   // 0x0000000141650EF0
extern const Vector4_140620470 g_0000000141650EA0;   // 0x0000000141650EA0

// A small vector with in-place storage for its first elements: the high bit of the capacity word marks in-place.
struct SmallVector_140620470
{
    void* pData;                            // 0x50
    unsigned long long nSize;               // 0x58
    unsigned long long nCapacity;           // 0x60
    unsigned long long n68;                 // 0x68
    char aStorage[0x100];                   // 0x70

    SmallVector_140620470() : pData(aStorage), nSize(0), nCapacity(0x8000000000000001ull), n68(), aStorage() {}
};

struct Node_140620470
{
    Vector4_140620470 tPosition = g_0000000141650EF0;       // 0x00
    Vector4_140620470 tRotation = g_0000000141650EA0;       // 0x10
    unsigned char nKind = 2;                                // 0x20
    unsigned char b21 = 0;                                  // 0x21
    unsigned char b22 = 0;                                  // 0x22
    unsigned char b23 = 0;                                  // 0x23
    int n24 = 0;                                            // 0x24
    int n28 = 0;                                            // 0x28
    float fScaleX = 1.0f;                                   // 0x2C
    float fScaleY = 1.0f;                                   // 0x30
    int nIndex = -1;                                        // 0x34
    unsigned char b38 = 1;                                  // 0x38
    unsigned char b39 = 1;                                  // 0x39
    unsigned char b3A = 1;                                  // 0x3A
    unsigned char b3B = 0;                                  // 0x3B
    unsigned char b3C = 0;                                  // 0x3C
    unsigned char b3D = 0;                                  // 0x3D
    unsigned char b3E = 1;                                  // 0x3E
    unsigned char b3F = 0;                                  // 0x3F
    void* p40 = nullptr;                                    // 0x40
    void* p48 = nullptr;                                    // 0x48
    SmallVector_140620470 tChildren;                        // 0x50
    unsigned long long a170[2] = {};                        // 0x170
    unsigned char b180 = 1;                                 // 0x180
    unsigned char b181 = 1;                                 // 0x181

    Node_140620470(void* pSource);
};

void sub_0000000140620530(Node_140620470* pNode, void* pSource);   // 0x0000000140620530

// 0x0000000140620470
Node_140620470::Node_140620470(void* pSource)
{
    sub_0000000140620530(this, pSource);
}
