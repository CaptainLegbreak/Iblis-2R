struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_141127990
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline buffer is in use
    char aInline[16];                       // 0x18

    __forceinline String_141127990()
    {
        pData = aInline;
        nCapacity = (long long)0x800000000000000F;
        nSize = 0;
        aInline[0] = 0;
    }

    __forceinline ~String_141127990()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// What the listeners get: whether the value differs from the previous one, and an (empty) text.
struct Change_141127990
{
    int bChanged;                           // 0x00
    String_141127990 tText;                 // 0x08

    __forceinline explicit Change_141127990(int bChangedIn) : bChanged(bChangedIn) {}
};

struct Listener_141127990
{
    virtual void Slot0();
    virtual void Invoke(const int* pValue, const Change_141127990* pChange);
};

// A callable kept inline or, with the low bit set, as a pointer to a heap object.
struct Callback_141127990
{
    union
    {
        unsigned long long nTaggedObject;
        unsigned char bOnHeap : 1;
    };

    __forceinline Listener_141127990* GetObject()
    {
        Listener_141127990* pObject = reinterpret_cast<Listener_141127990*>(this);
        if (bOnHeap)
            pObject = reinterpret_cast<Listener_141127990*>(nTaggedObject & ~1ull);
        return pObject;
    }
};

struct Setting_141127990
{
    char pad00[0x20];
    int nValue;                             // 0x20
    char pad24[4];
    Callback_141127990 tCallback;           // 0x28
    char pad30[0x24];
    int nPrevious;                          // 0x54
    int nCurrent;                           // 0x58
};

// Calls the setting's change callback with its value.
// 0x0000000141127990
void sub_0000000141127990(Setting_141127990* pSetting)
{
    Change_141127990 tChange(pSetting->nCurrent != pSetting->nPrevious);
    int nValue = pSetting->nValue;
    pSetting->tCallback.GetObject()->Invoke(&nValue, &tChange);
}
