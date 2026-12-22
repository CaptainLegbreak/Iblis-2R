// RapidJSON (MIT): reads a member as a string into pOut; false when the object has no such member or it is not a
// string.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct JsonValue
{
    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                        // +0x00
    char pad08[6];
    unsigned short flags;       // +0x0E

    bool IsString() const { return (flags >> 10) & 1; }
};

struct JsonMember
{
    JsonValue name;             // +0x00
    JsonValue value;            // +0x10
};

struct JsonObject
{
    unsigned int nSize;                 // +0x00
    unsigned int nCapacity;             // +0x04
    unsigned long long nMembers;        // +0x08: member array in the low 48 bits, flags above
};

JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_140035890;
struct JsonValue_237550;
String_140035890* sub_0000000140237550(void* pUnused, String_140035890* pOut, const JsonValue_237550* pValue);   // 0x0000000140237550

struct OwnedString_140907E00 : String_140088E90
{
    ~OwnedString_140907E00()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Document_140907E00
{
    JsonObject* pObject;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Name_140907E00
{
    const void* pName;
    Name_140907E00(const void* pNameIn) : pName(pNameIn) {}
};

// 0x0000000140907E00
bool sub_0000000140907E00(Document_140907E00* pDocument, Name_140907E00 tName, String_140088E90* pOut)
{
    JsonMember* pIt;
    JsonMember* pFound = *sub_0000000140069470(pDocument->pObject, &pIt, tName.pName);
    JsonMember* pEnd = (JsonMember*)(pDocument->pObject->nMembers & 0xFFFFFFFFFFFFull) + pDocument->pObject->nSize;
    if (pFound == pEnd || !pFound->value.IsString())
        return false;
    OwnedString_140907E00 tValue;
    pOut->MoveFrom(*(String_140088E90*)sub_0000000140237550(nullptr, (String_140035890*)&tValue, (const JsonValue_237550*)&pFound->value));
    return true;
}
