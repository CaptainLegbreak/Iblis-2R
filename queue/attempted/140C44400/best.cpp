// Removes from this array every entry whose three ids (+0x18, +0x1C, +0x20) also appear in tOther (std::remove_if
// with protobuf CopyFrom as the assignment), destroys the tail and shrinks the count.
#include <algorithm>

struct Message_00000001411765B0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
};

class Entry_140C44400
{
public:
    virtual ~Entry_140C44400();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();       // 0x18

    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;

    Entry_140C44400& operator=(const Entry_140C44400& from)
    {
        if (this != &from)
        {
            Clear();
            reinterpret_cast<Message_00000001411765B0*>(this)->MergeFrom(reinterpret_cast<const Message_00000001411765B0&>(from));
        }
        return *this;
    }
};

struct EntryList_140C44400
{
    Entry_140C44400* pData;             // 0x00
    unsigned long long nCount;          // 0x08
};

struct Entries_140C44400
{
    void* p00;                          // 0x00
    Entry_140C44400* pData;             // 0x08
    unsigned long long nCount;          // 0x10

    Entries_140C44400* RemoveAll(const EntryList_140C44400* pOther);
};

// 0x0000000140C44400
Entries_140C44400* Entries_140C44400::RemoveAll(const EntryList_140C44400* pOther)
{
    Entry_140C44400* pNewEnd = std::remove_if(pData, pData + nCount, [&](const Entry_140C44400& tEntry)
    {
        return std::find_if(pOther->pData, pOther->pData + pOther->nCount, [&](const Entry_140C44400& tOther)
        {
            return tOther.f_18 == tEntry.f_18 && tOther.f_1c == tEntry.f_1c && tOther.f_20 == tEntry.f_20;
        }) != pOther->pData + pOther->nCount;
    });
    for (Entry_140C44400* p = pNewEnd, *pEnd = pData + nCount; p != pEnd; ++p)
        p->~Entry_140C44400();
    nCount = pNewEnd - pData;
    return this;
}
