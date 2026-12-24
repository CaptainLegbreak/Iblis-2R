struct Node_0000000141462C30
{
    unsigned char aUnknown00[0x80];
    unsigned long long nUses;           // 0x80
};

struct InnerMap_1414790F0;

struct Text_1414790F0;
struct Map_1414790F0
{
    InnerMap_1414790F0& sub_00000001414790F0(const Text_1414790F0* pKey);   // 0x00000001414790F0
};
Node_0000000141462C30* sub_0000000141478F90(InnerMap_1414790F0* pTable, void* pValue);   // 0x0000000141478F90
// iblis: differs this caller reads a different counter on the node it returns

struct Source_0000000141462C30
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void* GetKey();
    virtual void* GetValue();
};

struct Entry_0000000141462C30
{
    unsigned char aUnknown000[0x18];
    unsigned char aTables[0x80 - 0x18];  // 0x18
    unsigned long long nVersion;         // 0x80
    unsigned char aUnknown088[0x1E8 - 0x88];
};

struct Owner_0000000141462C30
{
    Entry_0000000141462C30 aEntries[2];  // 0x000

    void Add(Source_0000000141462C30* pSource);
};

// For both entries: takes the value and key from the source, bumps the entry's version, finds the table for the key,
// adds the value there and counts one more use on the node it returns.
// 0x0000000141462C30
void Owner_0000000141462C30::Add(Source_0000000141462C30* pSource)
{
    for (Entry_0000000141462C30& tEntry : aEntries)
    {
        void* pValue = pSource->GetValue();
        void* pKey = pSource->GetKey();
        ++tEntry.nVersion;
        InnerMap_1414790F0* pTable = (&((Map_1414790F0*)(tEntry.aTables))->sub_00000001414790F0((const Text_1414790F0*)pKey));
        Node_0000000141462C30* pNode = sub_0000000141478F90(pTable, pValue);
        ++pNode->nUses;
    }
}
