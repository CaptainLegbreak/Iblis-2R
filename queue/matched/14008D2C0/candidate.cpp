struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Text_14008DF30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    ~Text_14008DF30()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Result_14008DF30;
void sub_000000014008DCB0(Text_14008DF30* pText, Result_14008DF30* pOut);   // 0x000000014008DCB0
struct SharedPointer_14008D7B0;
void sub_000000014008D7B0(SharedPointer_14008D7B0* pPointer);   // 0x000000014008D7B0

struct Value_14008D2C0
{
    int nKind;                              // 0x00
    void* pValue;                           // 0x08

    Value_14008D2C0() : nKind(0), pValue(nullptr) {}
};

struct Result_14008D2C0
{
    int nState;                             // 0x00
    Value_14008D2C0 tValue;                 // 0x08
    char tText[0x30];                       // 0x18
    void* pShared;                          // 0x48

    void Reset();
};

// Clears the result: no state, an empty value, no text and no shared object.
// 0x000000014008D2C0
void Result_14008D2C0::Reset()
{
    nState = 0;
    tValue = Value_14008D2C0();
    {
        Text_14008DF30 tEmpty;
        tEmpty.bOwned = false;
        sub_000000014008DCB0(&tEmpty, reinterpret_cast<Result_14008DF30*>(tText));
    }
    sub_000000014008D7B0(reinterpret_cast<SharedPointer_14008D7B0*>(&pShared));
}
