struct Value_141478F90
{
    unsigned char aUnknown00[0x58];
    unsigned long long nUses;           // 0x58
};

struct Map_141478F90;

struct Text_1414790F0;
struct Map_1414790F0
{
    Map_141478F90& sub_00000001414790F0(const Text_1414790F0* pKey);   // 0x00000001414790F0
};
struct Text_141478F90;
struct Map_141478F90
{
    Value_141478F90& sub_0000000141478F90(const Text_141478F90* pKey);   // 0x0000000141478F90
};

struct Entry_0000000141462AA0
{
    unsigned char aUnknown000[0x18];
    unsigned char aTables[0x60 - 0x18];  // 0x18
    unsigned long long nVersion;         // 0x60
    unsigned char aUnknown068[0x1E8 - 0x68];
};

struct Owner_0000000141462AA0
{
    Entry_0000000141462AA0 aEntries[2];  // 0x000

    void Add(void* pKey, void* pValue);
};

// For both entries: bumps the entry's version, finds the table for the key, adds the value there and counts one more
// use on the node it returns.
// 0x0000000141462AA0
void Owner_0000000141462AA0::Add(void* pKey, void* pValue)
{
    for (Entry_0000000141462AA0& tEntry : aEntries)
    {
        ++tEntry.nVersion;
        Map_141478F90* pTable = (&((Map_1414790F0*)(tEntry.aTables))->sub_00000001414790F0((const Text_1414790F0*)pKey));
        Value_141478F90* pNode = (&pTable->sub_0000000141478F90((const Text_141478F90*)pValue));
        ++pNode->nUses;
    }
}
