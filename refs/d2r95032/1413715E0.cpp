extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1413715E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Shared_1413715E0
{
    void* pObject;                          // 0x00
    RefCount_1413715E0* pControl;           // 0x08

    ~Shared_1413715E0()
    {
        RefCount_1413715E0* p = pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                p->DeleteThis();
        }
    }
};

template <class T> struct Node_1413715E0
{
    Node_1413715E0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    T tValue;                               // 0x10
};

template <class T> struct Map_1413715E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413715E0<T>** ppBuckets;          // 0x08
    unsigned long long nCount;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_1413715E0<T>* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1413715E0<T>* pNext = pNode->pNext;
                    pNode->~Node_1413715E0<T>();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

struct Owner_1413715E0
{
    char unk0x00[0x48];
    bool bReady;                            // 0x48
    char unk0x49[0x58 - 0x49];
    void* pCurrent;                         // 0x58
    char unk0x60[0x68 - 0x60];
    Map_1413715E0<Shared_1413715E0> tObjects;   // 0x68
    char unk0x80[0x88 - 0x80];
    Map_1413715E0<void*> tNames;            // 0x88

    void sub_00000001413715E0();
};

// Forgets everything that was registered: empties both maps and drops the current object.
// 0x00000001413715E0
void Owner_1413715E0::sub_00000001413715E0()
{
    bReady = false;
    tNames.Clear();
    pCurrent = nullptr;
    tObjects.Clear();
}
