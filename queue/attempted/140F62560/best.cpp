// 0x0000000140F62560  check an object against its "Owner" field (column found once by name in the schema)
#include <cstring>
struct Column_140F62560
{
    char pad00[0x30];
    const char* szName;             // 0x30
};

struct Schema_140F62560
{
    char pad00[0x1C];
    int nFirst;                     // 0x1C
    Column_140F62560** ppColumns;   // 0x20
    unsigned int nColumns;          // 0x28
};
extern Schema_140F62560* g_0000000141E0EDC0; // 0x0000000141E0EDC0
// iblis: differs other units only read it as a number; here it is the schema
extern int g_0000000141D38140; // 0x0000000141D38140

inline int FindColumn_140F62560(const Schema_140F62560* pSchema, const char* szName, unsigned long long nLength)
{
    for (unsigned int i = 0; i < pSchema->nColumns; ++i)
    {
        const char* szColumn = pSchema->ppColumns[i]->szName;
        if (szColumn && strlen(szColumn) == nLength && memcmp(szName, szColumn, nLength) == 0)
            return static_cast<int>(i);
    }
    return g_0000000141D38140;
}

struct Fields_140F62560
{
    char pad00[0x30];
    void** ppFields;                // 0x30
};

struct Item_140F62560;
struct Object_140F62560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Fields_140F62560* GetFields();     // 0x28

    bool sub_0000000140F62560(Item_140F62560* pItem);
};
char sub_00000001407F65C0(Object_140F62560* pObject, void* pField, Item_140F62560* pItem); // 0x00000001407F65C0

// 0x0000000140F62560
bool Object_140F62560::sub_0000000140F62560(Item_140F62560* pItem)
{
    static const int s_nOwner = g_0000000141E0EDC0->nFirst + FindColumn_140F62560(g_0000000141E0EDC0, "Owner", 5);
    return sub_00000001407F65C0(this, GetFields()->ppFields[s_nOwner], pItem) != 0;
}
