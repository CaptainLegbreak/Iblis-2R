extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_1410A1B20
{
    char aData[0x28];
};
struct Lock_1410A1B20
{
    Section_1410A1B20* pSection;
    Lock_1410A1B20(Section_1410A1B20& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_1410A1B20() { LeaveCriticalSection(pSection); }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the result is unused here
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0() { sub_000000014005CDB0(this, "", 0); }
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};
struct Argument_1410A2760;
struct Event_1410A2760
{
    char pad00[0x28];

    void Broadcast(Argument_1410A2760& tA, Argument_1410A2760& tB, unsigned long long nC, Argument_1410A2760& tD, Argument_1410A2760& tE);   // 0x00000001410A2760
};
struct MemberId_1410A1B20
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_1410A1B20& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// Someone in a channel.
struct Member_1410A1B20
{
    static Member_1410A1B20* default_instance_;     // 0x0000000141D207F8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_1410A1B20* pId;                        // 0x18
    ProtoString_14132B2C0* pName;           // 0x20
    char aUnknown28[0x68 - 0x28];           // 0x28

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_1410A1B20& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_1410A1B20
{
    Member_1410A1B20* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_1410A1B20* begin() const { return pData; }
    __forceinline Member_1410A1B20* end() const { return pData + nSize; }
};
// Something a member wrote.
struct Text_1410A1B20
{
    static Text_1410A1B20* default_instance_;       // 0x0000000141D20810

    char aUnknown00[0x18];
    MemberId_1410A1B20* pId;                        // 0x18
    ProtoString_14132B2C0* pText;           // 0x20
    char aUnknown28[0x40 - 0x28];
    unsigned long long nTime;               // 0x40

    __forceinline const MemberId_1410A1B20& GetId() const { return pId ? *pId : *default_instance_->pId; }
    __forceinline const ProtoString_14132B2C0& GetText() const { return *pText; }
};
struct Object_1410A1B20
{
    static Object_1410A1B20* default_instance_;     // 0x0000000141D20A90

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x30 - 0x14];
    Text_1410A1B20* pText;                          // 0x30

    __forceinline bool HasText() const { return (nHas >> 3) & 1; }
    __forceinline const Text_1410A1B20& GetText() const { return pText ? *pText : *default_instance_->pText; }
};
struct Channel_1410A1B20
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_1410A1B20 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_1410A1B20 tSection;                     // 0x198

    __forceinline Member_1410A1B20* FindMember(const MemberId_1410A1B20& tId)
    {
        Member_1410A1B20* p = tMembers.begin();
        for (Member_1410A1B20* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    bool sub_00000001410A1B20(const Object_1410A1B20* pMessage, Event_1410A2760* pEvent);
};

// Hands a member's text to the listeners, with the time and the member's name.
// 0x00000001410A1B20
bool Channel_1410A1B20::sub_00000001410A1B20(const Object_1410A1B20* pMessage, Event_1410A2760* pEvent)
{
    Lock_1410A1B20 tLock(tSection);
    if (!pMessage->HasText() || !pMessage->GetText().GetText().nSize)
        return false;
    Member_1410A1B20* pMember = FindMember(pMessage->GetText().GetId());
    String_1400357E0 sName;
    if (pMember)
        sub_00000001400648B0(&sName, pMember->pName->pData, pMember->pName->nSize);
    const ProtoString_14132B2C0& sText = pMessage->GetText().GetText();
    unsigned long long nTime = pMessage->GetText().nTime;
    pEvent->Broadcast((Argument_1410A2760&)tInfo, (Argument_1410A2760&)nTime, (unsigned long long)pMember, (Argument_1410A2760&)sName, (Argument_1410A2760&)sText);
    return true;
}
