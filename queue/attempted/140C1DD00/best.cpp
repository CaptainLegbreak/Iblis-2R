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

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140C1DD00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140C1DD00() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140C1DD00()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Manager;
struct Owner;
bool sub_0000000140C09180(Manager* pManager, Owner* pKey, String_140035890* pValue);   // 0x0000000140C09180

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// A string assigned by copying the other's text (0x140069E00), skipping self-assignment.
struct Text_140C1DD00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    Text_140C1DD00& operator=(const Text_140C1DD00& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

// An account's identity: its id and two names.
struct Identity_140C1DD00
{
    unsigned long long nId;                 // 0x00
    Text_140C1DD00 sName;                   // 0x08
    Text_140C1DD00 sTag;                    // 0x38
};

struct Account_140C1DD00
{
    char _unk0x00[0x30];
    Identity_140C1DD00* pIdentities;        // 0x30
    unsigned long long nIdentities;         // 0x38
};

struct Entry_140C1DD00
{
    unsigned long long nKey;                // 0x00
    char _unk0x08[0x70 - 0x08];
    Identity_140C1DD00 tIdentity;           // 0x70
    char _unk0xD8[0xE0 - 0xD8];
    int nStatus;                            // 0xE0
};

// An iterator over the entries.
struct Iterator_140C1DD00
{
    Entry_140C1DD00* pEntry;

    Iterator_140C1DD00(Entry_140C1DD00* p) : pEntry(p) {}
    bool operator!=(const Iterator_140C1DD00& tOther) const { return pEntry != tOther.pEntry; }
    bool operator==(const Iterator_140C1DD00& tOther) const { return pEntry == tOther.pEntry; }
    Entry_140C1DD00* operator->() const { return pEntry; }
    Iterator_140C1DD00& operator++() { ++pEntry; return *this; }
};

struct List_140C1DD00
{
    char _unk0x00[0x28];
    Entry_140C1DD00* pEntries;              // 0x28
    unsigned long long nEntries;            // 0x30
    char _unk0x38[0xBBF8 - 0x38];
    bool bPending;                          // 0xBBF8

    Iterator_140C1DD00 begin() { return Iterator_140C1DD00(pEntries); }
    Iterator_140C1DD00 end() { return Iterator_140C1DD00(pEntries + nEntries); }

    Iterator_140C1DD00 Find(unsigned long long nKey)
    {
        Iterator_140C1DD00 it = begin();
        for (Iterator_140C1DD00 itEnd = end(); it != itEnd; ++it)
        {
            if (it->nKey == nKey)
                break;
        }
        return it;
    }
    void sub_0000000140C1DD00(unsigned long long nKey, Account_140C1DD00* pAccount);
};

// Finds the entry for the key; when the registry knows the account and it has an identity, copies the first one
// in under the key and marks the entry done (3), otherwise clears its status. Always clears the pending flag.
// 0x0000000140C1DD00
void List_140C1DD00::sub_0000000140C1DD00(unsigned long long nKey, Account_140C1DD00* pAccount)
{
    Iterator_140C1DD00 it = Find(nKey);
    if (it != end())
    {
        Entry_140C1DD00* pEntry = it.pEntry;
        String_140C1DD00 sValue;
        Manager* pManager = (Manager*)sub_0000000140C062C0();
        int nStatus = 0;
        if (sub_0000000140C09180(pManager, (Owner*)pAccount, (String_140035890*)&sValue) && pAccount->nIdentities)
        {
            pEntry->tIdentity = pAccount->pIdentities[0];
            pEntry->tIdentity.nId = nKey;
            nStatus = 3;
        }
        pEntry->nStatus = nStatus;
    }
    bPending = false;
}
