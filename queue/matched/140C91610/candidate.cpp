// iblis: std:c++17
// Moves the ring's write position on; when the next slot is still in use (or the ring is empty) the ring is full: it
// rotates the slots so the oldest comes first, starts the read position at 0 and the write position at the old size,
// and doubles the slot vector (to 1 when empty).
#include <cstring>

extern const char g_00000001417A4588[];   // 0x00000001417A4588

struct Owned_140C91610
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct sub_0000000140D6C4F0_Object;
extern sub_0000000140D6C4F0_Object* CharacterCreated_default_instance_;   // 0x0000000141DEB898

// The generated protobuf message each slot starts with (vtable 0x1417A4588).
struct sub_0000000140D6C4F0_Object
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    Owned_140C91610* field1_;           // 0x18
    Owned_140C91610* field2_;           // 0x20
    Owned_140C91610* field3_;           // 0x28
    void* field4_;                      // 0x30

    sub_0000000140D6C4F0_Object(const sub_0000000140D6C4F0_Object& from)
        : pVtbl(g_00000001417A4588), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    ~sub_0000000140D6C4F0_Object()
    {
        pVtbl = g_00000001417A4588;
        SharedDtor();
        sub_0000000140A7CCF0(&_unknown_fields_);
    }
    sub_0000000140D6C4F0_Object& operator=(const sub_0000000140D6C4F0_Object& from)
    {
        CopyFrom(from);
        return *this;
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field2_ = 0;
        field3_ = 0;
        field4_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void SharedDtor()
    {
        if (this != CharacterCreated_default_instance_)
        {
            if (field1_)
                field1_->DeletingDestructor(1);
            if (field2_)
                field2_->DeletingDestructor(1);
            if (field3_)
                field3_->DeletingDestructor(1);
        }
    }
    void CopyFrom(const sub_0000000140D6C4F0_Object& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
    void Clear()
    {
        ((void (**)(sub_0000000140D6C4F0_Object*))pVtbl)[3](this);
    }
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MergeFrom(const sub_0000000140D6C4F0_Object& from);   // 0x0000000140D6CFF0
};

// A ring slot: the message and its status.
struct Slot_140C91610
{
    sub_0000000140D6C4F0_Object tMessage;             // 0x00
    int nStatus;                        // 0x38
};

struct SlotVector_140C94B00
{
    Slot_140C91610* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void Resize(unsigned long long nNewSize);   // 0x0000000140C94B00

    static __forceinline void Swap(Slot_140C91610& a, Slot_140C91610& b)
    {
        Slot_140C91610 tTemp(a);
        a = b;
        b = tTemp;
    }
    // Rotates the slots so the one at nMid comes first.
    __forceinline void Rotate(unsigned long long nMid)
    {
        Slot_140C91610* pFirst = pData;
        Slot_140C91610* pMiddle = pData + nMid;
        Slot_140C91610* pLast = pData + nSize;
        if (pFirst == pMiddle || pMiddle == pLast)
            return;
        Slot_140C91610* pNext = pMiddle;
        for (;;)
        {
            Swap(*pFirst, *pNext);
            ++pFirst;
            ++pNext;
            if (pFirst == pMiddle)
            {
                if (pNext == pLast)
                    break;
                pMiddle = pNext;
            }
            else if (pNext == pLast)
                pNext = pMiddle;
        }
    }
};

struct Ring_140C91610
{
    char pad00[8];
    SlotVector_140C94B00 tSlots;        // 0x08
    char pad20[0x40];
    unsigned long long nRead;           // 0x60
    unsigned long long nWrite;          // 0x68

    void Advance();
};

// 0x0000000140C91610
void Ring_140C91610::Advance()
{
    unsigned long long nSize = tSlots.nSize;
    unsigned long long nNext = nSize == 1 ? 0 : (nWrite + 1) % nSize;
    nWrite = nNext;
    if (nNext != nRead && tSlots.pData[nNext].nStatus == 0)
        return;
    tSlots.Rotate(nRead);
    nRead = 0;
    nWrite = tSlots.nSize;
    unsigned long long nNew = nWrite;
    if (!nNew || !(nNew *= 2))
        nNew = 1;
    tSlots.Resize(nNew);
}
