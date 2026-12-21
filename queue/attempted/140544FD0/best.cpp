#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable); // 0x0000000140085E30

struct Buffer_140544FD0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: not owned

    __forceinline Buffer_140544FD0() : pData(0), nSize(0), nCapacity(0) {}
    ~Buffer_140544FD0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

struct String48_140544FD0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // top bit: pData is the local buffer
    char aBuffer[48];

    __forceinline String48_140544FD0() { pData = aBuffer; nSize = 0; nCapacity = (long long)0x800000000000002Full; *pData = 0; }
    ~String48_140544FD0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Table_140544FD0
{
    D2BucketTable tBuckets;
    unsigned long long nCount;
    float fMaxLoad;

    __forceinline Table_140544FD0() { tBuckets.nBucketCount = 8; tBuckets.pBuckets = 0; nCount = 0; fMaxLoad = 1.0f; }
    ~Table_140544FD0() { Member_140079D20(&tBuckets); }
};

struct Settings_140544FD0
{
    Buffer_140544FD0 tBuffer;               // 0x00
    char _unk0x18[0x44];                    // 0x18
    float f5C = 1.0f;                       // 0x5C
    float f60 = 1.0f;                       // 0x60
    float f64 = 0.7f;                       // 0x64
    String48_140544FD0 sName;               // 0x68
    Table_140544FD0 tTable;                 // 0xB0

    __forceinline Settings_140544FD0() { _ReadWriteBarrier(); }

};

// The function-local settings instance.
// 0x0000000140544FD0
Settings_140544FD0* sub_0000000140544FD0()
{
    static Settings_140544FD0 s_tSettings;
    return &s_tSettings;
}
