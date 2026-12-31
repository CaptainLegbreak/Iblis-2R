// iblis: std:c++17
// argument 4 of sub_0000000141464340: never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60


struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0()
    {
        aBuffer[0] = 0;
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};


int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Message_141464170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};
bool sub_0000000140A04420(const Message_141464170* pMessage, String_1400357E0* pOut);   // 0x0000000140A04420
// iblis: differs the message, seen through the slots this unit calls

// What a message is counted under.
struct Message_1414639E0;
struct Names_1414639E0
{
    String_1400357E0 tFirst;                    // 0x00
    String_1400357E0 tSecond;                   // 0x28
};
Names_1414639E0 sub_00000001414639E0(const Message_1414639E0& tMessage);   // 0x00000001414639E0

struct Owner_0000000141462AA0
{
    void Add(void* pKey, void* pValue);   // 0x0000000141462AA0
};
struct Enqueuer_141464170;
bool sub_0000000141464340(Enqueuer_141464170* pThis, const String_1400357E0& tFirst, const String_1400357E0& tSecond, const String_1400357E0& tData, int nUnused, void* pContext);   // 0x0000000141464340
struct Enqueuer_141464170
{
    char a00[0x20];
    Owner_0000000141462AA0* pMetrics;                // 0x20

    bool sub_0000000141464170(const Message_141464170& tMessage, int nUnused, void* pContext);
};

// Queues a message's bytes, || counts it as rejected when it isn't complete || can't be written out.
// 0x0000000141464170
bool Enqueuer_141464170::sub_0000000141464170(const Message_141464170& tMessage, int nUnused, void* pContext)
{
    const Names_1414639E0 tNames(sub_00000001414639E0(reinterpret_cast<const Message_1414639E0&>(tMessage)));
    if (!tMessage.IsInitialized())
    {
        if (sub_000000014144F570() && sub_000000014144F570() <= 4)
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "Unable to Enqueue message, because the message is not initialized");
        pMetrics->Add((void*)&tNames.tFirst, (void*)&tNames.tSecond);
        return false;
    }
    String_1400357E0 tData;
    if (!sub_0000000140A04420(&tMessage, &tData))
    {
        if (sub_000000014144F570() && sub_000000014144F570() <= 4)
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "Unable to serialize message");
        pMetrics->Add((void*)&tNames.tFirst, (void*)&tNames.tSecond);
        return false;
    }
    return sub_0000000141464340(this, tNames.tFirst, tNames.tSecond, tData, 0, pContext);
}
