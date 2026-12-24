// Removes from this array every entry whose three ids (+0x18, +0x1C, +0x20) also appear in tOther (std::remove_if
// with protobuf CopyFrom as the assignment), destroys the tail and shrinks the count.
#include <algorithm>

struct Message_00000001410F2100
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
};

class Entry_140BC8FD0
{
public:
    virtual ~Entry_140BC8FD0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();       // 0x18

    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;

    Entry_140BC8FD0& operator=(const Entry_140BC8FD0& from)
    {
        if (this != &from)
        {
            Clear();
            reinterpret_cast<Message_00000001410F2100*>(this)->MergeFrom(reinterpret_cast<const Message_00000001410F2100&>(from));
        }
        return *this;
    }
};

struct EntryList_140BC8FD0
{
    Entry_140BC8FD0* pData;             // 0x00
    unsigned long long nCount;          // 0x08
};

struct Entries_140BC8FD0
{
    void* p00;                          // 0x00
    Entry_140BC8FD0* pData;             // 0x08
    unsigned long long nCount;          // 0x10

    Entries_140BC8FD0* RemoveAll(const EntryList_140BC8FD0* pOther);
};

// 0x0000000140BC8FD0
Entries_140BC8FD0* Entries_140BC8FD0::RemoveAll(const EntryList_140BC8FD0* pOther)
{
    Entry_140BC8FD0* pNewEnd = std::remove_if(pData, pData + nCount, [&](const Entry_140BC8FD0& tEntry)
    {
        return std::find_if(pOther->pData, pOther->pData + pOther->nCount, [&](const Entry_140BC8FD0& tOther)
        {
            return tOther.f_18 == tEntry.f_18 && tOther.f_1c == tEntry.f_1c && tOther.f_20 == tEntry.f_20;
        }) != pOther->pData + pOther->nCount;
    });
    for (Entry_140BC8FD0* p = pNewEnd, *pEnd = pData + nCount; p != pEnd; ++p)
        p->~Entry_140BC8FD0();
    nCount = pNewEnd - pData;
    return this;
}
