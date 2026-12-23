#include <intrin.h>

struct IAllocator_140D37ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140D37ED0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140D37ED0
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~String_140D37ED0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_140D37ED0
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Vector_140D37ED0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct RefCount_140D37ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Shared_140D37ED0
{
    void* pObject;                          // 0x00
    RefCount_140D37ED0* pRep;               // 0x08

    ~Shared_140D37ED0()
    {
        RefCount_140D37ED0* pRepCopy = pRep;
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

struct GlobalAllocator_140D37ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern GlobalAllocator_140D37ED0 g_0000000141A87F18;   // 0x0000000141A87F18

struct PtrB8_140D37ED0
{
    void* p;
    ~PtrB8_140D37ED0()
    {
        if (p)
            g_0000000141A87F18.Free(p);
    }
};

void sub_000000014084CCB0(void* p);   // 0x000000014084CCB0
void sub_0000000140666FD0(void* p);   // 0x0000000140666FD0

struct Ptr178_140D37ED0
{
    void* p;
    ~Ptr178_140D37ED0()
    {
        if (p)
            sub_000000014084CCB0(p);
    }
};

struct Base_140D37ED0
{
    ~Base_140D37ED0()
    {
        sub_0000000140666FD0(this);
    }
};

struct Owner_140D37ED0 : Base_140D37ED0
{
    char pad00[0xB8];
    PtrB8_140D37ED0 tB8;                    // 0xB8
    char padC0[0x110 - 0xC0];
    String_140D37ED0 t110;                  // 0x110
    char pad128[0x138 - 0x128];
    String_140D37ED0 t138;                  // 0x138
    char pad150[0x168 - 0x150];
    Shared_140D37ED0 t168;                  // 0x168
    Ptr178_140D37ED0 t178;                  // 0x178
    String_140D37ED0 t180;                  // 0x180
    char pad198[0x238 - 0x198];
    Shared_140D37ED0 t238;                  // 0x238
    Vector_140D37ED0 t248;                  // 0x248
    char pad260[0x10];

    ~Owner_140D37ED0();
};

// 0x0000000140D37ED0
Owner_140D37ED0::~Owner_140D37ED0()
{
}
