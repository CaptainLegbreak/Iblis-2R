struct Value_1415075D0
{
    unsigned char aUnknown00[0x58];
    unsigned long long nUses;           // 0x58
};

struct Map_1415075D0;

struct Text_141507730;
struct Map_141507730
{
    Map_1415075D0& sub_0000000141507730(const Text_141507730* pKey);   // 0x0000000141507730
};
struct Text_1415075D0;
struct Map_1415075D0
{
    Value_1415075D0& sub_00000001415075D0(const Text_1415075D0* pKey);   // 0x00000001415075D0
};

struct Entry_00000001414F10D0
{
    unsigned char aUnknown000[0x18];
    unsigned char aTables[0x60 - 0x18];  // 0x18
    unsigned long long nVersion;         // 0x60
    unsigned char aUnknown068[0x1E8 - 0x68];
};

struct Owner_00000001414F10D0
{
    Entry_00000001414F10D0 aEntries[2];  // 0x000

    void Add(void* pKey, void* pValue);
};

// For both entries: bumps the entry's version, finds the table for the key, adds the value there and counts one more
// use on the node it returns.
// 0x00000001414F10D0
void Owner_00000001414F10D0::Add(void* pKey, void* pValue)
{
    for (Entry_00000001414F10D0& tEntry : aEntries)
    {
        ++tEntry.nVersion;
        Map_1415075D0* pTable = (&((Map_141507730*)(tEntry.aTables))->sub_0000000141507730((const Text_141507730*)pKey));
        Value_1415075D0* pNode = (&pTable->sub_00000001415075D0((const Text_1415075D0*)pValue));
        ++pNode->nUses;
    }
}
