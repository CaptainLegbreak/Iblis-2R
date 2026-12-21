// Destructor body of a container object: drops the shared pointer first, then the members go in reverse order
// (three arena-backed arrays, two arrays with their own destroy functions, and the shared pointer again).
#include <intrin.h>

struct IAllocator_1408D6DB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Array_140979230;
void sub_0000000140979230(Array_140979230* pArray);   // 0x0000000140979230
struct Array_1409792A0;
void sub_00000001409792A0(Array_1409792A0* a);   // 0x00000001409792A0
struct Element_140979B70 { char aData[0x20]; };
void sub_0000000140979B70(Element_140979B70* pFirst, Element_140979B70* pLast);   // 0x0000000140979B70
struct Element_140979C10 { char aData[0x20]; };
void sub_0000000140979C10(Element_140979C10* pBegin, Element_140979C10* pEnd);   // 0x0000000140979C10

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1409696A0
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    static void Release(RefCount_1401B1C30* pCount)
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
        RefCount_1401B1C30* pCount = pRep;
        pObject = nullptr;
        pRep = nullptr;
        Release(pCount);
    }

    ~SharedPtr_1409696A0()
    {
        Release(pRep);
    }
};

template <class T, void (*Destroy)(T*, T*)>
struct ArenaArray_1409696A0
{
    T* pData;                       // 0x00
    long long nSize;                // 0x08
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char pad18[8];

    ~ArenaArray_1409696A0()
    {
        Destroy(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct PlainArray_1409696A0
{
    void* pData;                    // 0x00
    long long nSize;                // 0x08
    long long nCapacity;            // 0x10

    ~PlainArray_1409696A0()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Array1409792A0Member_1409696A0
{
    char aData[0x20];
    ~Array1409792A0Member_1409696A0() { sub_00000001409792A0(reinterpret_cast<Array_1409792A0*>(this)); }
};

struct Array140979230Member_1409696A0
{
    char aData[0x20];
    ~Array140979230Member_1409696A0() { sub_0000000140979230(reinterpret_cast<Array_140979230*>(this)); }
};

struct Container_1409696A0
{
    void* p00;                                                                          // 0x00
    SharedPtr_1409696A0 tShared;                                                        // 0x08
    char pad18[8];
    Array1409792A0Member_1409696A0 tArray20;                                            // 0x20
    ArenaArray_1409696A0<Element_140979C10, sub_0000000140979C10> tArray40;             // 0x40
    Array140979230Member_1409696A0 tArray60;                                            // 0x60
    ArenaArray_1409696A0<Element_140979B70, sub_0000000140979B70> tArray80;             // 0x80
    PlainArray_1409696A0 tArrayA0;                                                      // 0xA0

    ~Container_1409696A0();
};

// 0x00000001409696A0
Container_1409696A0::~Container_1409696A0()
{
    tShared.reset();
}
