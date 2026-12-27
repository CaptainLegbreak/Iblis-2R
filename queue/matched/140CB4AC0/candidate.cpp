#include <intrin.h>

struct IAllocator_140CB4AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140CB4AC0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same objects under the type names this unit uses

struct String_140CB4AC0
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~String_140CB4AC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_140CB4AC0
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Vector_140CB4AC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct RefCount_140CB4AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Shared_140CB4AC0
{
    void* pObject;                          // 0x00
    RefCount_140CB4AC0* pRep;               // 0x08

    ~Shared_140CB4AC0()
    {
        RefCount_140CB4AC0* pRepCopy = pRep;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRepCopy->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRepCopy->DeleteThis();
            }
        }
    }
};

struct GlobalAllocator_140CB4AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
// iblis: differs the same objects under the type names this unit uses

struct PtrB8_140CB4AC0
{
    void* p;
    ~PtrB8_140CB4AC0()
    {
        if (p)
            ((GlobalAllocator_140CB4AC0*)g_0000000141998D18)->Free(p);
    }
};

void sub_00000001407DBB70(void* p);   // 0x00000001407DBB70
void sub_00000001405F7690(void* p);   // 0x00000001405F7690
// iblis: differs the same objects under the type names this unit uses

struct Ptr178_140CB4AC0
{
    void* p;
    ~Ptr178_140CB4AC0()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
};

struct Base_140CB4AC0
{
    ~Base_140CB4AC0()
    {
        sub_00000001405F7690(this);
    }
};

struct Owner_140CB4AC0 : Base_140CB4AC0
{
    char pad00[0xB8];
    PtrB8_140CB4AC0 tB8;                    // 0xB8
    char padC0[0x110 - 0xC0];
    String_140CB4AC0 t110;                  // 0x110
    char pad128[0x138 - 0x128];
    String_140CB4AC0 t138;                  // 0x138
    char pad150[0x168 - 0x150];
    Shared_140CB4AC0 t168;                  // 0x168
    Ptr178_140CB4AC0 t178;                  // 0x178
    String_140CB4AC0 t180;                  // 0x180
    char pad198[0x238 - 0x198];
    Shared_140CB4AC0 t238;                  // 0x238
    Vector_140CB4AC0 t248;                  // 0x248
    char pad260[0x10];

    ~Owner_140CB4AC0();
};

// 0x0000000140CB4AC0
Owner_140CB4AC0::~Owner_140CB4AC0()
{
}
