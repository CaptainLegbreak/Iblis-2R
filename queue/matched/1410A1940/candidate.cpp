extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_1410A1940
{
    char aData[0x28];
};
struct Lock_1410A1940
{
    Section_1410A1940* pSection;
    Lock_1410A1940(Section_1410A1940& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_1410A1940() { LeaveCriticalSection(pSection); }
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
struct Argument_14106F9F0;
struct Event_14106F9F0
{
    char pad00[0x28];

    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};
struct RepeatedPtrField_1406C5E70
{
    void** elements_;                       // 0x00
    int current_size_;                      // 0x08
    int allocated_size_;                    // 0x0C
    int total_size_;                        // 0x10

    void MergeFrom(const RepeatedPtrField_1406C5E70& other);   // 0x00000001406C5E70
    __forceinline void CopyFrom(const RepeatedPtrField_1406C5E70& other)
    {
        if (this == &other)
            return;
        current_size_ = 0;
        MergeFrom(other);
    }
};
struct MemberId_1410A1940
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_1410A1940& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// A member of a channel, a generated protobuf message.
struct Member_1410A1940
{
    static Member_1410A1940* default_instance_;     // 0x0000000141D207F8

    virtual void* Destroy(unsigned int nFlags);

    void* pMetadata;                        // 0x08
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_1410A1940* pId;                        // 0x18
    char aUnknown20[0x30 - 0x20];
    RepeatedPtrField_1406C5E70 tRoles;      // 0x30
    char aUnknown48[0x68 - 0x48];

    __forceinline const MemberId_1410A1940& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_1410A1940
{
    Member_1410A1940* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_1410A1940* begin() const { return pData; }
    __forceinline Member_1410A1940* end() const { return pData + nSize; }
};
// The new roles of one member.
struct Change_1410A1940
{
    static Change_1410A1940* default_instance_;     // 0x0000000141D20818

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_1410A1940* pId;                        // 0x18
    RepeatedPtrField_1406C5E70 tRoles;      // 0x20

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_1410A1940& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Object_1410A1940
{
    char aUnknown00[0x30];
    Change_1410A1940** ppChanges;                   // 0x30
    int nChanges;                           // 0x38
};
struct MessageArray_1410A2D10;
void sub_00000001410A2D10(MessageArray_1410A2D10* pArray, unsigned long long nMinimum);   // 0x00000001410A2D10
struct MessageArray_1410A2D10
{
    Member_1410A1940* pData;                        // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    MessageArray_1410A2D10() : pData(nullptr), nCount(0), nCapacity(0), bBorrowed(0) {}
    ~MessageArray_1410A2D10()
    {
        // non-original: an inlined helper of the original has a small char buffer that goes away; it only keeps the
        // parameters' home slots free.
        char aBuffer[16];
        aBuffer[0] = 0;
        for (Member_1410A1940* p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
            p->Destroy(0);
        if (!bBorrowed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
    void Add(const Member_1410A1940& tMember);   // 0x00000001410A2C10
};
struct Channel_1410A1940
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_1410A1940 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_1410A1940 tSection;                     // 0x198

    __forceinline Member_1410A1940* FindMember(const MemberId_1410A1940& tId)
    {
        Member_1410A1940* p = tMembers.begin();
        for (Member_1410A1940* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    bool sub_00000001410A1940(const Object_1410A1940* pMessage, Event_14106F9F0* pEvent);
};

// Takes over the new roles of some members and tells the listeners which members changed.
// 0x00000001410A1940
bool Channel_1410A1940::sub_00000001410A1940(const Object_1410A1940* pMessage, Event_14106F9F0* pEvent)
{
    Lock_1410A1940 tLock(tSection);
    MessageArray_1410A2D10 tChanged;
    sub_00000001410A2D10(&tChanged, pMessage->nChanges);
    for (int i = 0; i < pMessage->nChanges; ++i)
    {
        const Change_1410A1940& tChange = *pMessage->ppChanges[i];
        if (!tChange.HasId())
            return false;
        Member_1410A1940* pMember = FindMember(tChange.GetId());
        if (pMember)
        {
            pMember->tRoles.CopyFrom(tChange.tRoles);
            tChanged.Add(*pMember);
        }
    }
    if (tChanged.nCount)
    {
        pEvent->Broadcast((Argument_14106F9F0&)tInfo, (Argument_14106F9F0&)tChanged);
        return true;
    }
    return false;
}
