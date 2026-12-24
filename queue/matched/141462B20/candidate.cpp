struct Node_0000000141462B20
{
    unsigned char aUnknown00[0x70];
    unsigned long long nUses;           // 0x70
};

struct InnerMap_1414790F0;

struct Text_1414790F0;
struct Map_1414790F0
{
    InnerMap_1414790F0& sub_00000001414790F0(const Text_1414790F0* pKey);   // 0x00000001414790F0
};
Node_0000000141462B20* sub_0000000141478F90(InnerMap_1414790F0* pTable, void* pValue);   // 0x0000000141478F90
// iblis: differs this caller reads a different counter on the node it returns

struct Source_0000000141462B20
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void* GetKey();
    virtual void* GetValue();
};

struct Entry_0000000141462B20
{
    unsigned char aUnknown000[0x18];
    unsigned char aTables[0x78 - 0x18];  // 0x18
    unsigned long long nVersion;         // 0x78
    unsigned char aUnknown080[0x1E8 - 0x80];
};

struct Owner_0000000141462B20
{
    Entry_0000000141462B20 aEntries[2];  // 0x000

    void Add(Source_0000000141462B20* pSource);
};

// For both entries: takes the value and key from the source, bumps the entry's version, finds the table for the key,
// adds the value there and counts one more use on the node it returns.
// 0x0000000141462B20
void Owner_0000000141462B20::Add(Source_0000000141462B20* pSource)
{
    for (Entry_0000000141462B20& tEntry : aEntries)
    {
        void* pValue = pSource->GetValue();
        void* pKey = pSource->GetKey();
        ++tEntry.nVersion;
        InnerMap_1414790F0* pTable = (&((Map_1414790F0*)(tEntry.aTables))->sub_00000001414790F0((const Text_1414790F0*)pKey));
        Node_0000000141462B20* pNode = sub_0000000141478F90(pTable, pValue);
        ++pNode->nUses;
    }
}
