// Destructor body of a container object: drops the shared pointer first, then the members go in reverse order
// (three arena-backed arrays, two arrays with their own destroy functions, and the shared pointer again).
#include <intrin.h>

struct IAllocator_1408658B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Array_140906860;
void sub_0000000140906860(Array_140906860* pArray);   // 0x0000000140906860
struct Array_1409068D0;
void sub_00000001409068D0(Array_1409068D0* a);   // 0x00000001409068D0
struct Element_1409071A0 { char aData[0x20]; };
void sub_00000001409071A0(Element_1409071A0* pFirst, Element_1409071A0* pLast);   // 0x00000001409071A0
struct Element_140843D40 { char aData[0x20]; };
void sub_0000000140843D40(Element_140843D40* pBegin, Element_140843D40* pEnd);   // 0x0000000140843D40

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1408F69D0
{
    void* pObject;                  // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    static void Release(RefCount_1401742E0* pCount)
    {
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }

    void reset()
    {
        RefCount_1401742E0* pCount = pRep;
        pObject = nullptr;
        pRep = nullptr;
        Release(pCount);
    }

    ~SharedPtr_1408F69D0()
    {
        Release(pRep);
    }
};

template <class T, void (*Destroy)(T*, T*)>
struct ArenaArray_1408F69D0
{
    T* pData;                       // 0x00
    long long nSize;                // 0x08
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char pad18[8];

    ~ArenaArray_1408F69D0()
    {
        Destroy(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_1408658B0*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct PlainArray_1408F69D0
{
    void* pData;                    // 0x00
    long long nSize;                // 0x08
    long long nCapacity;            // 0x10

    ~PlainArray_1408F69D0()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_1408658B0*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Array1409068D0Member_1408F69D0
{
    char aData[0x20];
    ~Array1409068D0Member_1408F69D0() { sub_00000001409068D0(reinterpret_cast<Array_1409068D0*>(this)); }
};

struct Array140906860Member_1408F69D0
{
    char aData[0x20];
    ~Array140906860Member_1408F69D0() { sub_0000000140906860(reinterpret_cast<Array_140906860*>(this)); }
};

struct Container_1408F69D0
{
    void* p00;                                                                          // 0x00
    SharedPtr_1408F69D0 tShared;                                                        // 0x08
    char pad18[8];
    Array1409068D0Member_1408F69D0 tArray20;                                            // 0x20
    ArenaArray_1408F69D0<Element_140843D40, sub_0000000140843D40> tArray40;             // 0x40
    Array140906860Member_1408F69D0 tArray60;                                            // 0x60
    ArenaArray_1408F69D0<Element_1409071A0, sub_00000001409071A0> tArray80;             // 0x80
    PlainArray_1408F69D0 tArrayA0;                                                      // 0xA0

    ~Container_1408F69D0();
};

// 0x00000001408F69D0
Container_1408F69D0::~Container_1408F69D0()
{
    tShared.reset();
}
