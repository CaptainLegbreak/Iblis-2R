struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_1405A26B0;
void Payload_1402A5F60(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

// A 0x28-byte payload: an owned buffer (capacity negative when not owned) and more.
struct Payload_140C2D9A0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x10];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060

    ~Payload_140C2D9A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Header_140672660
{
    int nFirst;
    int nSecond;
    int nThird;

};

struct Entry_140672660
{
    Header_140672660 tHeader;               // 0x00
    char pad0C[0x04];
    Payload_140C2D9A0 tPayload;             // 0x10
    void* pValue;                           // 0x38

    Entry_140672660(const Entry_140672660& tOther) : tHeader(tOther.tHeader), tPayload(tOther.tPayload), pValue(tOther.pValue) {}

    void Assign(const Entry_140672660& tOther)
    {
        tHeader.nFirst = tOther.tHeader.nFirst;
        tHeader.nSecond = tOther.tHeader.nSecond;
        tHeader.nThird = tOther.tHeader.nThird;
        Payload_1402A5F60((Inner_1405A26B0*)&tPayload, (Inner_1405A26B0*)&tOther.tPayload);
        pValue = tOther.pValue;
    }
};

// Swaps the two entries.
// 0x0000000140672660
void sub_0000000140672660(Entry_140672660* pFirst, Entry_140672660* pSecond)
{
    Entry_140672660 tTemp(*pFirst);
    pFirst->Assign(*pSecond);
    pSecond->Assign(tTemp);
}
