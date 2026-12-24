#include <cstring>

namespace blz
{
struct string
{
    char* m_str;                            // 0x00
    unsigned long long m_len;               // 0x08
    unsigned long long m_cap : 63;          // 0x10
    unsigned long long m_flag : 1;
    char m_storage[16];                     // 0x18

    string() : m_str(m_storage), m_len(0), m_cap(15), m_flag(1) { *m_str = 0; }

};

struct vector
{
    void* m_begin;                          // 0x00
    void* m_end;                            // 0x08
    void* m_capacity;                       // 0x10

    vector() : m_begin(nullptr), m_end(nullptr), m_capacity(nullptr) {}
};

struct hash_map
{
    unsigned long long m_bucketCount;       // 0x00
    void* m_buckets;                        // 0x08
    unsigned long long m_size;              // 0x10
    float m_maxLoad;                        // 0x18

    hash_map() : m_bucketCount(8), m_maxLoad(1.0f) { m_size = 0; m_buckets = nullptr; }
};
}

struct sub_00000001403340B0_Value
{
    int nA;
    int nB;
    int nC;
};
sub_00000001403340B0_Value* sub_00000001403340B0(sub_00000001403340B0_Value* pValue);   // 0x00000001403340B0

struct Item_1403340B0
{
    sub_00000001403340B0_Value tValue;      // 0x00
    int n0C;                                // 0x0C

    Item_1403340B0() { sub_00000001403340B0(&tValue); }
};

struct Block_140333EC0
{
    int aData[10];                          // 0x00

    Block_140333EC0() { memset(aData, 0, sizeof(aData)); }
};

struct Settings_140333EC0
{
    char unk0x000[0xC0];
    blz::string t0C0;                       // 0x0C0
    bool b0E8;                              // 0x0E8
    blz::vector t0F0;                       // 0x0F0
    blz::string t108;                       // 0x108
    blz::string t130;                       // 0x130
    blz::string t158;                       // 0x158
    blz::vector t180;                       // 0x180
    char unk0x198[0x2B0 - 0x198];
    blz::vector t2B0;                       // 0x2B0
    char unk0x2C8[0x5D8 - 0x2C8];
    Item_1403340B0 a5D8[6];                 // 0x5D8
    char unk0x638[0x700 - 0x638];
    blz::vector a700[6];                    // 0x700
    char unk0x790[0x9B0 - 0x790];
    blz::vector t9B0;                       // 0x9B0
    int n9C8;                               // 0x9C8
    Block_140333EC0 t9CC;                   // 0x9CC
    int n9F4;                               // 0x9F4
    blz::hash_map t9F8;                     // 0x9F8

    Settings_140333EC0();
};

// 0x0000000140333EC0
Settings_140333EC0::Settings_140333EC0() : b0E8(false), n9F4(0)
{
}
