struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A RapidJSON value: 16 bytes, the flags in the upper 16 bits of the pointer.
struct JsonValue
{
    union
    {
        int nInt;
        unsigned int nUint;
        char aShort[14];
        struct
        {
            unsigned int nLength;
            unsigned int nHash;
            unsigned long long nPointer;    // the text in the low 48 bits
        } tLong;
        struct
        {
            unsigned short aPad[7];
            unsigned short nFlags;
        } tFlags;
    } data;

    unsigned short Flags() const { return data.tFlags.nFlags; }
    bool IsString() const { return (Flags() & 0x400) != 0; }
    const char* GetString() const { return (Flags() & 0x1000) ? data.aShort : (const char*)(data.tLong.nPointer & 0xFFFFFFFFFFFFull); }
};
struct JsonMember
{
    JsonValue tName;                    // 0x00
    JsonValue value;                   // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08: member array in the low 48 bits, flags above
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140066420

inline JsonMember* End_14090B530(JsonObject* pObject)
{
    return (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
}

// The members' iterator, as FindMember returns it.
struct JsonIterator_14090B530
{
    JsonMember* pMember;

    JsonIterator_14090B530() {}
    explicit JsonIterator_14090B530(JsonMember* p) : pMember(p) {}
    bool operator!=(const JsonIterator_14090B530& other) const { return pMember != other.pMember; }
    JsonMember* operator->() const { return pMember; }
};
inline JsonIterator_14090B530 MemberEnd_14090B530(JsonObject* pObject)
{
    return JsonIterator_14090B530(End_14090B530(pObject));
}
inline JsonIterator_14090B530 Find_14090B530(JsonObject* pObject, JsonIterator_14090B530* pStorage, const char* szName)
{
    return *(JsonIterator_14090B530*)FindMember(pObject, (JsonMember**)pStorage, szName);
}

// The member's text, or null when there is none or it isn't a string.
inline const char* GetString_14090B530(JsonObject* pObject, JsonIterator_14090B530& tIt, const char* szName)
{
    JsonIterator_14090B530 tFound = Find_14090B530(pObject, &tIt, szName);
    if (tFound != MemberEnd_14090B530(pObject) && tFound->value.IsString())
        return tFound->value.GetString();
    return nullptr;
}

unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
// The FNV-1a hash of a text without regard to case, as the compile-time recursion.
__forceinline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400C5D90(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}
inline unsigned int Get_14090B530(JsonObject* pObject, JsonIterator_14090B530& tIt, const char* szName)
{
    JsonIterator_14090B530 tFound = Find_14090B530(pObject, &tIt, szName);
    if (tFound != MemberEnd_14090B530(pObject) && tFound->value.IsString())
        return HashText(tFound->value.GetString(), 0x811C9DC5);
    return 0x811C9DC5;
}

struct String_14050DBB0;
String_14050DBB0* sub_000000014050DBB0(String_14050DBB0* pString, const char* pText);   // 0x000000014050DBB0
struct Name_14090B530
{
    unsigned char aData[0x30];

    __forceinline Name_14090B530(const char* szText) { sub_000000014050DBB0((String_14050DBB0*)this, szText); }
};

// A named parameter.
struct Parameter_14090B530
{
    virtual void Slot0();   // 0x0000000140909DB0
    virtual void Slot1();   // 0x000000014090BAB0
    Name_14090B530 sName;                         // 0x08

    __forceinline Parameter_14090B530(const char* szName) : sName(szName) {}
};
struct TypedParameter_14090B530 : Parameter_14090B530
{
    unsigned int value;                     // 0x38

    __forceinline TypedParameter_14090B530(const char* szName, unsigned int value_) : Parameter_14090B530(szName), value(value_) {}
};

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

// The shared pointer's reference counts.
struct RefCount_14090B530
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_14090B530(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};
// The control block with the object in place.
struct Control_14090B530 : RefCount_14090B530
{
    TypedParameter_14090B530 tObject;             // 0x10

    __forceinline Control_14090B530(const char* const& szName, const unsigned int& value) : RefCount_14090B530(g_0000000141645AF8), tObject(szName, value) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct Shared_14090B530
{
    Parameter_14090B530* pObject;                 // 0x00
    RefCount_14090B530* pControl;                 // 0x08
};

// Makes the parameter that a JSON object with "parameterName" and "value" describes; the value is kept as its hash.
// 0x000000014090B530
Shared_14090B530* sub_000000014090B530(Shared_14090B530* pResult, JsonObject* pObject)
{
    JsonIterator_14090B530 tIt;
    const char* szName = GetString_14090B530(pObject, tIt, "parameterName");
    unsigned int nValue = Get_14090B530(pObject, tIt, "value");
    Control_14090B530* pControl = new Control_14090B530(szName, nValue);
    pResult->pObject = &pControl->tObject;
    pResult->pControl = pControl;
    return pResult;
}
