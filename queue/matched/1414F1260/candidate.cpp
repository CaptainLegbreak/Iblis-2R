struct Node_00000001414F1260
{
    unsigned char aUnknown00[0x80];
    unsigned long long nUses;           // 0x80
};

struct InnerMap_141507730;

struct Text_141507730;
struct Map_141507730
{
    InnerMap_141507730& sub_0000000141507730(const Text_141507730* pKey);   // 0x0000000141507730
};
Node_00000001414F1260* sub_00000001415075D0(InnerMap_141507730* pTable, void* pValue);   // 0x00000001415075D0
// iblis: differs this caller reads a different counter on the node it returns

struct Source_00000001414F1260
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void* GetKey();
    virtual void* GetValue();
};

struct Entry_00000001414F1260
{
    unsigned char aUnknown000[0x18];
    unsigned char aTables[0x80 - 0x18];  // 0x18
    unsigned long long nVersion;         // 0x80
    unsigned char aUnknown088[0x1E8 - 0x88];
};

struct Owner_00000001414F1260
{
    Entry_00000001414F1260 aEntries[2];  // 0x000

    void Add(Source_00000001414F1260* pSource);
};

// For both entries: takes the value and key from the source, bumps the entry's version, finds the table for the key,
// adds the value there and counts one more use on the node it returns.
// 0x00000001414F1260
void Owner_00000001414F1260::Add(Source_00000001414F1260* pSource)
{
    for (Entry_00000001414F1260& tEntry : aEntries)
    {
        void* pValue = pSource->GetValue();
        void* pKey = pSource->GetKey();
        ++tEntry.nVersion;
        InnerMap_141507730* pTable = (&((Map_141507730*)(tEntry.aTables))->sub_0000000141507730((const Text_141507730*)pKey));
        Node_00000001414F1260* pNode = sub_00000001415075D0(pTable, pValue);
        ++pNode->nUses;
    }
}
