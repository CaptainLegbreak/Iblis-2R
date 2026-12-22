// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140088E90() : pData(aBuffer), nSize(0), nCapacity(0xF), bLocal(1) { aBuffer[0] = 0; }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Result_14008DF30;
struct String_140C17E80;
Result_14008DF30* sub_0000000140C17E80(Result_14008DF30* pOut, String_140C17E80* pString);   // 0x0000000140C17E80

struct OptionalInt64_140C10F30
{
    long long nValue;       // 0x00
    bool bHasValue;         // 0x08

    OptionalInt64_140C10F30() : bHasValue(false) {}
    void MoveFrom(OptionalInt64_140C10F30& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                nValue = tOther.nValue;
            else
            {
                nValue = tOther.nValue;
                bHasValue = true;
            }
        }
        else if (bHasValue)
            bHasValue = false;
    }
};

// The trailing group: an optional string and four optional values, each with its own flag.
struct Tail_140C10F30
{
    char aString[0x28];     // 0x00
    bool bHasString;        // 0x28
    char a29[7];
    char a30[8];
    bool bHas38;            // 0x38
    char a39[0xF];
    bool bHas48;            // 0x48
    char a49[0xF];
    bool bHas58;            // 0x58
    char a59[0xF];
    bool bHas68;            // 0x68
    char a69[7];

    Tail_140C10F30() : bHasString(false), bHas38(false), bHas48(false), bHas58(false), bHas68(false) {}
};

struct Record_140C10F30
{
    long long nId;                      // 0x00
    bool b08;                           // 0x08
    char a09[7];
    int nKind;                          // 0x10
    String_140088E90 tName;             // 0x18
    String_140088E90 tText;             // 0x40
    OptionalInt64_140C10F30 tValue;     // 0x68
    Tail_140C10F30 tTail;               // 0x78

    Record_140C10F30(Record_140C10F30& tOther);
};

// Move constructor: default-constructs every member, then moves the other record's members in.
// 0x0000000140C10F30
Record_140C10F30::Record_140C10F30(Record_140C10F30& tOther) : nId(0), b08(false)
{
    nId = tOther.nId;
    nKind = tOther.nKind;
    tName.MoveFrom(tOther.tName);
    tText.MoveFrom(tOther.tText);
    tValue.MoveFrom(tOther.tValue);
    sub_0000000140C17E80(reinterpret_cast<Result_14008DF30*>(&tTail), reinterpret_cast<String_140C17E80*>(&tOther.tTail));
}
