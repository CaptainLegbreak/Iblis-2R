extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);

struct Section_141126070
{
    char aData[0x28];
};
struct Lock_141126070
{
    Section_141126070* pSection;
    Lock_141126070(Section_141126070& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_141126070() { LeaveCriticalSection(pSection); }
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
struct Argument_1410F3CD0;
struct Event_1410F3CD0
{
    char pad00[0x28];

    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
struct RepeatedPtrField_140735B70
{
    void** elements_;                       // 0x00
    int current_size_;                      // 0x08
    int allocated_size_;                    // 0x0C
    int total_size_;                        // 0x10

    void sub_0000000140735B70(const RepeatedPtrField_140735B70& other);   // 0x0000000140735B70
    __forceinline void CopyFrom(const RepeatedPtrField_140735B70& other)
    {
        if (this == &other)
            return;
        current_size_ = 0;
        sub_0000000140735B70(other);
    }
};
struct MemberId_141126070
{
    char aUnknown00[0x18];
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    __forceinline bool operator==(const MemberId_141126070& t) const { return n18 == t.n18 && n1C == t.n1C && n20 == t.n20; }
};
// A member of a channel, a generated protobuf message.
struct Member_141126070
{
    static Member_141126070* default_instance_;     // 0x0000000141E0F9B0

    virtual void* Destroy(unsigned int nFlags);

    void* pMetadata;                        // 0x08
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_141126070* pId;                        // 0x18
    char aUnknown20[0x30 - 0x20];
    RepeatedPtrField_140735B70 tRoles;      // 0x30
    char aUnknown48[0x68 - 0x48];

    __forceinline const MemberId_141126070& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Members_141126070
{
    Member_141126070* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Member_141126070* begin() const { return pData; }
    __forceinline Member_141126070* end() const { return pData + nSize; }
};
// The new roles of one member.
struct Change_141126070
{
    static Change_141126070* default_instance_;     // 0x0000000141E0F9C8

    char aUnknown00[0x10];
    unsigned int nHas;                      // 0x10
    int nCachedSize;                        // 0x14
    MemberId_141126070* pId;                        // 0x18
    RepeatedPtrField_140735B70 tRoles;      // 0x20

    __forceinline bool HasId() const { return nHas & 1; }
    __forceinline const MemberId_141126070& GetId() const { return pId ? *pId : *default_instance_->pId; }
};
struct Object_141126070
{
    char aUnknown00[0x30];
    Change_141126070** ppChanges;                   // 0x30
    int nChanges;                           // 0x38
};
struct MessageArray_141127440;
void sub_0000000141127440(MessageArray_141127440* pArray, unsigned long long nMinimum);   // 0x0000000141127440
struct MessageArray_141127440
{
    Member_141126070* pData;                        // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    MessageArray_141127440() : pData(nullptr), nCount(0), nCapacity(0), bBorrowed(0) {}
    ~MessageArray_141127440()
    {
        // non-original: an inlined helper of the original has a small char buffer that goes away; it only keeps the
        // parameters' home slots free.
        char aBuffer[16];
        aBuffer[0] = 0;
        for (Member_141126070* p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
            p->Destroy(0);
        if (!bBorrowed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
    void sub_0000000141127340(const Member_141126070& tMember);   // 0x0000000141127340
};
struct Channel_141126070
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    char tInfo[0xB0 - 0x10];                // 0x10
    Members_141126070 tMembers;                     // 0xB0
    char aUnknownC8[0x198 - 0xC8];
    Section_141126070 tSection;                     // 0x198

    __forceinline Member_141126070* FindMember(const MemberId_141126070& tId)
    {
        Member_141126070* p = tMembers.begin();
        for (Member_141126070* pEnd = tMembers.end(); p != pEnd; ++p)
        {
            if (p->GetId() == tId)
                break;
        }
        return p == tMembers.end() ? nullptr : p;
    }
    bool sub_0000000141126070(const Object_141126070* pMessage, Event_1410F3CD0* pEvent);
};

// Takes over the new roles of some members and tells the listeners which members changed.
// 0x0000000141126070
bool Channel_141126070::sub_0000000141126070(const Object_141126070* pMessage, Event_1410F3CD0* pEvent)
{
    Lock_141126070 tLock(tSection);
    MessageArray_141127440 tChanged;
    sub_0000000141127440(&tChanged, pMessage->nChanges);
    for (int i = 0; i < pMessage->nChanges; ++i)
    {
        const Change_141126070& tChange = *pMessage->ppChanges[i];
        if (!tChange.HasId())
            return false;
        Member_141126070* pMember = FindMember(tChange.GetId());
        if (pMember)
        {
            pMember->tRoles.CopyFrom(tChange.tRoles);
            tChanged.sub_0000000141127340(*pMember);
        }
    }
    if (tChanged.nCount)
    {
        pEvent->Broadcast((Argument_1410F3CD0&)tInfo, (Argument_1410F3CD0&)tChanged);
        return true;
    }
    return false;
}
