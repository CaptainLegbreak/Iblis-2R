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

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140BA3030
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140BA3030() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140BA3030()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Manager;
struct Owner;
bool sub_0000000140B8E4B0(Manager* pManager, Owner* pKey, String_1400357E0* pValue);   // 0x0000000140B8E4B0

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

// A string assigned by copying the other's text (0x1400648B0), skipping self-assignment.
struct Text_140BA3030
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    Text_140BA3030& operator=(const Text_140BA3030& tOther)
    {
        if (this != &tOther)
            sub_00000001400648B0(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

// An account's identity: its id and two names.
struct Identity_140BA3030
{
    unsigned long long nId;                 // 0x00
    Text_140BA3030 sName;                   // 0x08
    Text_140BA3030 sTag;                    // 0x38
};

struct Account_140BA3030
{
    char _unk0x00[0x30];
    Identity_140BA3030* pIdentities;        // 0x30
    unsigned long long nIdentities;         // 0x38
};

struct Entry_140BA3030
{
    unsigned long long nKey;                // 0x00
    char _unk0x08[0x70 - 0x08];
    Identity_140BA3030 tIdentity;           // 0x70
    char _unk0xD8[0xE0 - 0xD8];
    int nStatus;                            // 0xE0
};

// An iterator over the entries.
struct Iterator_140BA3030
{
    Entry_140BA3030* pEntry;

    Iterator_140BA3030(Entry_140BA3030* p) : pEntry(p) {}
    bool operator!=(const Iterator_140BA3030& tOther) const { return pEntry != tOther.pEntry; }
    bool operator==(const Iterator_140BA3030& tOther) const { return pEntry == tOther.pEntry; }
    Entry_140BA3030* operator->() const { return pEntry; }
    Iterator_140BA3030& operator++() { ++pEntry; return *this; }
};

struct List_140BA3030
{
    char _unk0x00[0x28];
    Entry_140BA3030* pEntries;              // 0x28
    unsigned long long nEntries;            // 0x30
    char _unk0x38[0xBBF8 - 0x38];
    bool bPending;                          // 0xBBF8

    Iterator_140BA3030 begin() { return Iterator_140BA3030(pEntries); }
    Iterator_140BA3030 end() { return Iterator_140BA3030(pEntries + nEntries); }

    Iterator_140BA3030 Find(unsigned long long nKey)
    {
        Iterator_140BA3030 it = begin();
        for (Iterator_140BA3030 itEnd = end(); it != itEnd; ++it)
        {
            if (it->nKey == nKey)
                break;
        }
        return it;
    }
    void sub_0000000140BA3030(unsigned long long nKey, Account_140BA3030* pAccount);
};

// Finds the entry for the key; when the registry knows the account and it has an identity, copies the first one
// in under the key and marks the entry done (3), otherwise clears its status. Always clears the pending flag.
// 0x0000000140BA3030
void List_140BA3030::sub_0000000140BA3030(unsigned long long nKey, Account_140BA3030* pAccount)
{
    Iterator_140BA3030 it = Find(nKey);
    if (it != end())
    {
        Entry_140BA3030* pEntry = it.pEntry;
        String_140BA3030 sValue;
        Manager* pManager = (Manager*)sub_0000000140B8B7B0();
        int nStatus = 0;
        if (sub_0000000140B8E4B0(pManager, (Owner*)pAccount, (String_1400357E0*)&sValue) && pAccount->nIdentities)
        {
            pEntry->tIdentity = pAccount->pIdentities[0];
            pEntry->tIdentity.nId = nKey;
            nStatus = 3;
        }
        pEntry->nStatus = nStatus;
    }
    bPending = false;
}
