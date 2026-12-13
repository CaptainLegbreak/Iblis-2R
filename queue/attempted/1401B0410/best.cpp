extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1401AFD10 { char _unk0x00[0x80]; };

struct Entry_1401B0410
{
    void* pObject;                     // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08
    char pad10[0x18];
    void* pData;                       // 0x28
    unsigned long long nCount;         // 0x30
    long long nCapacity;               // 0x38, negative: storage not owned
    char pad40[0x40];

    ~Entry_1401B0410()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedDecrement(&pCount->nUses) == 0)
        {
            pCount->Destroy();
            if (_InterlockedDecrement(&pCount->nWeaks) == 0)
                pCount->DeleteThis();
        }
    }
};

// Destroys one 0x80-byte entry: frees its owned buffer, then drops its shared reference.
// 0x00000001401B0410
void sub_00000001401B0410(Element_1401AFD10* pElement)
{
    ((Entry_1401B0410*)pElement)->~Entry_1401B0410();
}
