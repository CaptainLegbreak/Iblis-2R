struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1402C26A0
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    Buffer_1402C26A0() : pData(0), nCount(0), nCapacity(0) {}

    ~Buffer_1402C26A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    Buffer_1402C26A0& operator=(Buffer_1402C26A0&& tOther)
    {
        if (this != &tOther)
        {
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = tOther.pData;
            nCount = tOther.nCount;
            nCapacity = tOther.nCapacity;
            tOther.pData = 0;
            tOther.nCount = 0;
            tOther.nCapacity = 0;
        }
        return *this;
    }
};

struct Source_1402C26A0
{
    long long n0;                 // 0x00
    char unk0x08[0x08];
    int n10;                      // 0x10
    int n14;                      // 0x14
};

struct State_1402C26A0
{
    int nIndex;                   // 0x00
    int n04;                      // 0x04
    Buffer_1402C26A0 tBuffer;     // 0x08

    State_1402C26A0() : nIndex(-1), n04(0) {}
};

struct Timer_1402C26A0 : State_1402C26A0
{
    long long n20;                // 0x20
    int nDuration;                // 0x28
};

// Restarts the timer from the source: resets the state and sets the duration to sixty times the source's total.
// 0x00000001402C26A0
void sub_00000001402C26A0(Timer_1402C26A0* pThis, const Source_1402C26A0* pSource)
{
    pThis->n20 = pSource->n0;
    pThis->nDuration = (pSource->n14 + pSource->n10) * 60;
    static_cast<State_1402C26A0&>(*pThis) = State_1402C26A0();
}
