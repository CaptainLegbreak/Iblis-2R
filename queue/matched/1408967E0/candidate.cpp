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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140066420

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_1400357E0;
struct JsonValue_237550;
String_1400357E0* sub_00000001401F2800(void* pUnused, String_1400357E0* pOut, const JsonValue_237550* pValue);   // 0x00000001401F2800

struct OwnedString_1408967E0 : String_14007A040
{
    ~OwnedString_1408967E0()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Document_1408967E0
{
    JsonObject* pObject;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Name_1408967E0
{
    const void* pName;
    Name_1408967E0(const void* pNameIn) : pName(pNameIn) {}
};

// 0x00000001408967E0
bool sub_00000001408967E0(Document_1408967E0* pDocument, Name_1408967E0 tName, String_14007A040* pOut)
{
    JsonMember* pIt;
    JsonMember* pFound = *FindMember(pDocument->pObject, &pIt, tName.pName);
    JsonMember* pEnd = (JsonMember*)(pDocument->pObject->nMembers & 0xFFFFFFFFFFFFull) + pDocument->pObject->nSize;
    if (pFound == pEnd || !pFound->value.IsString())
        return false;
    OwnedString_1408967E0 tValue;
    pOut->MoveFrom(*(String_14007A040*)sub_00000001401F2800(nullptr, (String_1400357E0*)&tValue, (const JsonValue_237550*)&pFound->value));
    return true;
}
