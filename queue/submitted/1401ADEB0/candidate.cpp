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

#pragma pack(push, 4)
struct Entry_1401ADEB0
{
    void* pObject;                         // 0x00
    RefCount_0000000140847080* pRefCount;  // 0x08
    int n10;                               // 0x10
    void* p14;                             // 0x14
    double f1C;                            // 0x1C
    int n24;                               // 0x24
    int n28;                               // 0x28
    int n2C;                               // 0x2C
    int n30;                               // 0x30

    ~Entry_1401ADEB0()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};
#pragma pack(pop)

// Destroys a range of entries, dropping each one's shared reference.
// 0x00000001401ADEB0
void sub_00000001401ADEB0(Entry_1401ADEB0* pFirst, Entry_1401ADEB0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1401ADEB0();
}
