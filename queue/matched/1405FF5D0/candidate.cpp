extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct WeakPtr_1405FF5D0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline WeakPtr_1405FF5D0& operator=(const WeakPtr_1405FF5D0& tOther)
    {
        RefCount_0000000140847080* pNewRef = tOther.pRefCount;
        void* pNewObject = tOther.pObject;
        if (pNewRef)
            _InterlockedExchangeAdd(&pNewRef->nWeaks, 1);
        pObject = pNewObject;
        RefCount_0000000140847080* pOldRef = pRefCount;
        pRefCount = pNewRef;
        if (pOldRef && _InterlockedExchangeAdd(&pOldRef->nWeaks, -1) == 1)
            pOldRef->DeleteThis();
        return *this;
    }
};

struct Part_140600F50
{
    char aData[0x50];

    void Bind(const WeakPtr_1405FF5D0& tOwner, void* p2, void* p3);   // 0x0000000140600F50
};

struct Element_140597540
{
    unsigned long long n00;                 // 0x00
    Part_140600F50 tFirst;                  // 0x08
    Part_140600F50 tSecond;                 // 0x58
    char aUnkA8[0x18];
};

struct Object_14057D6D0
{
    Element_140597540* pData;               // 0x000
    unsigned long long nSize;               // 0x008
    char unk0x010[0x318 - 0x10];
    WeakPtr_1405FF5D0 tOwner;               // 0x318
};

// Binds both parts of every element to an owner, then keeps a weak reference to it.
// 0x00000001405FF5D0
void sub_00000001405FF5D0(Object_14057D6D0* pThis, const WeakPtr_1405FF5D0& tOwner, void* p2, void* p3)
{
    for (Element_140597540* p = pThis->pData, *pEnd = pThis->pData + pThis->nSize; p != pEnd; ++p)
    {
        p->tFirst.Bind(tOwner, p2, p3);
        p->tSecond.Bind(tOwner, p2, p3);
    }
    pThis->tOwner = tOwner;
}
