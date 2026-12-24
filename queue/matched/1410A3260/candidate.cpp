struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1410A3260
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline buffer is in use
    char aInline[16];                       // 0x18

    __forceinline String_1410A3260()
    {
        pData = aInline;
        nCapacity = (long long)0x800000000000000F;
        nSize = 0;
        aInline[0] = 0;
    }

    __forceinline ~String_1410A3260()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// What the listeners get: whether the value differs from the previous one, and an (empty) text.
struct Change_1410A3260
{
    int bChanged;                           // 0x00
    String_1410A3260 tText;                 // 0x08

    __forceinline explicit Change_1410A3260(int bChangedIn) : bChanged(bChangedIn) {}
};

struct Listener_1410A3260
{
    virtual void Slot0();
    virtual void Invoke(const int* pValue, const Change_1410A3260* pChange);
};

// A callable kept inline or, with the low bit set, as a pointer to a heap object.
struct Callback_1410A3260
{
    union
    {
        unsigned long long nTaggedObject;
        unsigned char bOnHeap : 1;
    };

    __forceinline Listener_1410A3260* GetObject()
    {
        Listener_1410A3260* pObject = reinterpret_cast<Listener_1410A3260*>(this);
        if (bOnHeap)
            pObject = reinterpret_cast<Listener_1410A3260*>(nTaggedObject & ~1ull);
        return pObject;
    }
};

struct Setting_1410A3260
{
    char pad00[0x20];
    int nValue;                             // 0x20
    char pad24[4];
    Callback_1410A3260 tCallback;           // 0x28
    char pad30[0x24];
    int nPrevious;                          // 0x54
    int nCurrent;                           // 0x58
};

// Calls the setting's change callback with its value.
// 0x00000001410A3260
void sub_00000001410A3260(Setting_1410A3260* pSetting)
{
    Change_1410A3260 tChange(pSetting->nCurrent != pSetting->nPrevious);
    int nValue = pSetting->nValue;
    pSetting->tCallback.GetObject()->Invoke(&nValue, &tChange);
}
