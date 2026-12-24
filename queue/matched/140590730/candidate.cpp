extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct WeakPtr_140590730
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    __forceinline WeakPtr_140590730& operator=(const WeakPtr_140590730& tOther)
    {
        RefCount_00000001407D5F40* pNewRef = tOther.pRefCount;
        void* pNewObject = tOther.pObject;
        if (pNewRef)
            _InterlockedExchangeAdd(&pNewRef->nWeaks, 1);
        pObject = pNewObject;
        RefCount_00000001407D5F40* pOldRef = pRefCount;
        pRefCount = pNewRef;
        if (pOldRef && _InterlockedExchangeAdd(&pOldRef->nWeaks, -1) == 1)
            pOldRef->DeleteThis();
        return *this;
    }
};

struct Part_140592090
{
    char aData[0x50];

    void Bind(const WeakPtr_140590730& tOwner, void* p2, void* p3);   // 0x0000000140592090
};

struct Element_140528C10
{
    unsigned long long n00;                 // 0x00
    Part_140592090 tFirst;                  // 0x08
    Part_140592090 tSecond;                 // 0x58
    char aUnkA8[0x18];
};

struct Object_14050ECC0
{
    Element_140528C10* pData;               // 0x000
    unsigned long long nSize;               // 0x008
    char unk0x010[0x318 - 0x10];
    WeakPtr_140590730 tOwner;               // 0x318
};

// Binds both parts of every element to an owner, then keeps a weak reference to it.
// 0x0000000140590730
void sub_0000000140590730(Object_14050ECC0* pThis, const WeakPtr_140590730& tOwner, void* p2, void* p3)
{
    for (Element_140528C10* p = pThis->pData, *pEnd = pThis->pData + pThis->nSize; p != pEnd; ++p)
    {
        p->tFirst.Bind(tOwner, p2, p3);
        p->tSecond.Bind(tOwner, p2, p3);
    }
    pThis->tOwner = tOwner;
}
