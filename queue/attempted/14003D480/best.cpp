// Fills in the reflection descriptor of dmFilter: its name, its 6-byte size and its three fields (categoryBits and
// includeMask as unsigned 16-bit values at 0 and 2, groupIndex as a signed 16-bit value at 4), kept in a
// function-local static table built on first use, plus the type's handler (0x140765E30).
struct sub_0000000140765E30_Value;
void sub_0000000140765E30(sub_0000000140765E30_Value* pValue);   // 0x0000000140765E30

struct Field_14003D480
{
    const char* szName;                     // 0x00
    unsigned long long nOffset;             // 0x08
    unsigned long long nType;               // 0x10

    Field_14003D480(const char* szNameIn, unsigned long long nOffsetIn, unsigned long long nTypeIn)
        : szName(szNameIn), nOffset(nOffsetIn), nType(nTypeIn) {}
};

struct TypeDesc_14003D480
{
    const char* szName;                     // 0x00
    const Field_14003D480* pFields;         // 0x08
    int nSize;                              // 0x10
    int nFieldCount;                        // 0x14
    void (*pfnHandler)(sub_0000000140765E30_Value*);   // 0x18
};
extern TypeDesc_14003D480 g_0000000141DE11C0;   // 0x0000000141DE11C0

struct dmFilter
{
    unsigned short categoryBits;            // 0x00
    unsigned short includeMask;             // 0x02
    short groupIndex;                       // 0x04
};

template <class T> struct TypeCode_14003D480;
template <> struct TypeCode_14003D480<unsigned short> { static unsigned long long Get() { return 6; } };
template <> struct TypeCode_14003D480<short> { static unsigned long long Get() { return 3; } };

#define FIELD_OFFSET_14003D480(T, m) ((unsigned long long)&((T*)nullptr)->m)

// 0x000000014003D480
void sub_000000014003D480()
{
    static Field_14003D480 s_aFields[] = {
        Field_14003D480("categoryBits", FIELD_OFFSET_14003D480(dmFilter, categoryBits), TypeCode_14003D480<unsigned short>::Get()),
        Field_14003D480("includeMask", FIELD_OFFSET_14003D480(dmFilter, includeMask), TypeCode_14003D480<unsigned short>::Get()),
        Field_14003D480("groupIndex", FIELD_OFFSET_14003D480(dmFilter, groupIndex), TypeCode_14003D480<short>::Get()),
    };
    g_0000000141DE11C0.nFieldCount = 3;
    g_0000000141DE11C0.pfnHandler = sub_0000000140765E30;
    g_0000000141DE11C0.pFields = s_aFields;
    g_0000000141DE11C0.szName = "dmFilter";
    g_0000000141DE11C0.nSize = sizeof(dmFilter);
}
