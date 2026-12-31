// iblis: std:c++17
// argument 2 of sub_0000000141464170: never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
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

struct Message_141464170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};
// What a message is counted under.
struct Message_1414639E0;
struct Names_1414639E0
{
    String_1400357E0 tFirst;                    // 0x00
    String_1400357E0 tSecond;                   // 0x28
};
Names_1414639E0 sub_00000001414639E0(const Message_1414639E0& tMessage);   // 0x00000001414639E0

struct Value_141478F90
{
    unsigned char aUnknown00[0x58];
    unsigned long long nUses;                   // 0x58
};
struct Map_141478F90;
struct Text_1414790F0;
struct Map_1414790F0
{
    Map_141478F90& sub_00000001414790F0(const Text_1414790F0* pKey);   // 0x00000001414790F0
};
struct Text_141478F90;
struct Map_141478F90
{
    Value_141478F90& sub_0000000141478F90(const Text_141478F90* pKey);   // 0x0000000141478F90
};
struct Entry_0000000141462AA0
{
    unsigned char aUnknown000[0x18];
    unsigned char aTables[0x60 - 0x18];         // 0x18
    unsigned long long nVersion;                // 0x60
    unsigned char aUnknown068[0x1E8 - 0x68];
};
struct Owner_0000000141462AA0
{
    Entry_0000000141462AA0 aEntries[2];         // 0x000

    // The verified body, inlined here.
    __forceinline void Add(const String_1400357E0& tKey, const String_1400357E0& tValue)
    {
        for (Entry_0000000141462AA0& tEntry : aEntries)
        {
            ++tEntry.nVersion;
            Map_141478F90* pTable = &((Map_1414790F0*)tEntry.aTables)->sub_00000001414790F0((const Text_1414790F0*)&tKey);
            Value_141478F90* pNode = &pTable->sub_0000000141478F90((const Text_141478F90*)&tValue);
            ++pNode->nUses;
        }
    }
};
extern "C" char __iso_volatile_load8(const volatile char* pAddress);
#pragma intrinsic(__iso_volatile_load8)

struct State_141464020
{
    char a00[0x10];
    char bStopped;                              // 0x10: other threads set it; read without ordering, as the library writes it
    char a11[2];
    bool bEnabled;                              // 0x13

    __forceinline bool IsOpen() const { return __iso_volatile_load8(&bStopped) == 0 && bEnabled; }
};
struct Enqueuer_141464170
{
    char a00[0x18];
    State_141464020* pState;                    // 0x18
    Owner_0000000141462AA0* pMetrics;           // 0x20

    bool sub_0000000141464170(const Message_141464170& tMessage, int nUnused, void* pContext);   // 0x0000000141464170
    bool sub_0000000141463F10(const Message_141464170& tMessage, void* pContext);
};

// Queues a message, or counts it as rejected while the queue is closed.
// 0x0000000141463F10
bool Enqueuer_141464170::sub_0000000141463F10(const Message_141464170& tMessage, void* pContext)
{
    const Names_1414639E0 tNames(sub_00000001414639E0(reinterpret_cast<const Message_1414639E0&>(tMessage)));
    if (sub_000000014144F570())
        sub_000000014144F570();
    if (pState->IsOpen())
        return sub_0000000141464170(tMessage, 0, pContext);
    pMetrics->Add(tNames.tFirst, tNames.tSecond);
    if (sub_000000014144F570())
        sub_000000014144F570();
    return false;
}
