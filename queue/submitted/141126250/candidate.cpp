extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_141126250
{
    char aData[0x28];
};
struct Lock_141126250
{
    Section_141126250* pSection;
    Lock_141126250(Section_141126250& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141126250() { LeaveCriticalSection(pSection); }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the result is unused here
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140035890() { sub_000000014005CDA0(this, g_00000001415F6C40, 0); }
    ~String_140035890()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};
struct Argument_141126E90;
struct Event_141126E90
{
    char pad00[0x28];

    void Broadcast(Argument_141126E90& tA, Argument_141126E90& tB, unsigned long long nC, Argument_141126E90& tD, Argument_141126E90& tE);   // 0x0000000141126E90
};
struct MemberId_141126250
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_141126250& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// Someone in a channel.
struct Member_141126250
{
    static Member_141126250* default_instance_;     // 0x0000000141E0F9B0

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_141126250* pId;                        // 0x18
    ProtoString_1413B9650* pName;           // 0x20
    char aUnknown28[0x68 - 0x28];           // 0x28

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_141126250& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_141126250
{
    Member_141126250* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_141126250* begin() const { return pData; }
    __forceinline Member_141126250* end() const { return pData + nSize; }
};
// Something a member wrote.
struct Text_141126250
{
    static Text_141126250* default_instance_;       // 0x0000000141E0F9D0

    char aUnknown00[0x18];
    MemberId_141126250* pId;                        // 0x18
    ProtoString_1413B9650* pText;           // 0x20
    char aUnknown28[0x40 - 0x28];
    unsigned long long nTime;               // 0x40

    __forceinline const MemberId_141126250& GetId() const { return pId ? *pId : *default_instance_->pId; }
    __forceinline const ProtoString_1413B9650& GetText() const { return *pText; }
};
struct Object_141126250
{
    static Object_141126250* default_instance_;     // 0x0000000141E0FCE0

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    char aUnknown14[0x30 - 0x14];
    Text_141126250* pText;                          // 0x30

    __forceinline bool HasText() const { return (nHas >> 3) & 1; }
    __forceinline const Text_141126250& GetText() const { return pText ? *pText : *default_instance_->pText; }
};
struct Channel_141126250
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_141126250 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_141126250 tSection;                     // 0x198

    __forceinline Member_141126250* FindMember(const MemberId_141126250& tId)
    {
        Member_141126250* p = tMembers.begin();
        for (Member_141126250* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    bool sub_0000000141126250(const Object_141126250* pMessage, Event_141126E90* pEvent);
};

// Hands a member's text to the listeners, with the time and the member's name.
// 0x0000000141126250
bool Channel_141126250::sub_0000000141126250(const Object_141126250* pMessage, Event_141126E90* pEvent)
{
    Lock_141126250 tLock(tSection);
    if (!pMessage->HasText() || !pMessage->GetText().GetText().nSize)
        return false;
    Member_141126250* pMember = FindMember(pMessage->GetText().GetId());
    String_140035890 sName;
    if (pMember)
        sub_0000000140069E00(&sName, pMember->pName->pData, pMember->pName->nSize);
    const ProtoString_1413B9650& sText = pMessage->GetText().GetText();
    unsigned long long nTime = pMessage->GetText().nTime;
    pEvent->Broadcast((Argument_141126E90&)tInfo, (Argument_141126E90&)nTime, (unsigned long long)pMember, (Argument_141126E90&)sName, (Argument_141126E90&)sText);
    return true;
}
