struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470

inline JsonMember* End_14097DF40(JsonObject* pObject)
{
    return (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
}

// The members' iterator, as FindMember returns it.
struct JsonIterator_14097DF40
{
    JsonMember* pMember;

    JsonIterator_14097DF40() {}
    explicit JsonIterator_14097DF40(JsonMember* p) : pMember(p) {}
    bool operator!=(const JsonIterator_14097DF40& other) const { return pMember != other.pMember; }
    JsonMember* operator->() const { return pMember; }
};
inline JsonIterator_14097DF40 MemberEnd_14097DF40(JsonObject* pObject)
{
    return JsonIterator_14097DF40(End_14097DF40(pObject));
}
inline JsonIterator_14097DF40 Find_14097DF40(JsonObject* pObject, JsonIterator_14097DF40* pStorage, const char* szName)
{
    return *(JsonIterator_14097DF40*)FindMember(pObject, (JsonMember**)pStorage, szName);
}

// The member's text, or null when there is none or it isn't a string.
inline const char* GetString_14097DF40(JsonObject* pObject, JsonIterator_14097DF40& tIt, const char* szName)
{
    JsonIterator_14097DF40 tFound = Find_14097DF40(pObject, &tIt, szName);
    if (tFound != MemberEnd_14097DF40(pObject) && tFound->value.IsString())
        return tFound->value.GetString();
    return nullptr;
}

unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
// The FNV-1a hash of a text, as the compile-time recursion.
__forceinline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText ? sub_00000001402C2400(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}
inline unsigned int Get_14097DF40(JsonObject* pObject, JsonIterator_14097DF40& tIt, const char* szName)
{
    JsonIterator_14097DF40 tFound = Find_14097DF40(pObject, &tIt, szName);
    if (tFound != MemberEnd_14097DF40(pObject) && tFound->value.IsString())
        return HashText(tFound->value.GetString(), 0x811C9DC5);
    return 0x811C9DC5;
}

struct String_14057C5C0;
String_14057C5C0* sub_000000014057C5C0(String_14057C5C0* pString, const char* pText);   // 0x000000014057C5C0
struct Name_14097DF40
{
    unsigned char aData[0x30];

    __forceinline Name_14097DF40(const char* szText) { sub_000000014057C5C0((String_14057C5C0*)this, szText); }
};

// A named parameter.
struct Parameter_14097DF40
{
    virtual void Slot0();   // 0x000000014097C7D0
    virtual void Slot1();   // 0x000000014097E650
    Name_14097DF40 sName;                         // 0x08

    __forceinline Parameter_14097DF40(const char* szName) : sName(szName) {}
};
struct TypedParameter_14097DF40 : Parameter_14097DF40
{
    unsigned int value;                     // 0x38

    __forceinline TypedParameter_14097DF40(const char* szName, unsigned int value_) : Parameter_14097DF40(szName), value(value_) {}
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0

// The shared pointer's reference counts.
struct RefCount_14097DF40
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_14097DF40(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};
// The control block with the object in place.
struct Control_14097DF40 : RefCount_14097DF40
{
    TypedParameter_14097DF40 tObject;             // 0x10

    __forceinline Control_14097DF40(const char* const& szName, const unsigned int& value) : RefCount_14097DF40(g_00000001417320F0), tObject(szName, value) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct Shared_14097DF40
{
    Parameter_14097DF40* pObject;                 // 0x00
    RefCount_14097DF40* pControl;                 // 0x08
};

struct NameHash_14097DF40
{
    unsigned int nHash;
};

// Makes the parameter that a JSON object with "parameterName" and "value" describes; the value is kept as its hash.
// 0x000000014097DF40
Shared_14097DF40* sub_000000014097DF40(Shared_14097DF40* pResult, JsonObject* pObject)
{
    JsonIterator_14097DF40 tIt;
    const char* szName = GetString_14097DF40(pObject, tIt, "parameterName");
    NameHash_14097DF40 tValue;
    tValue.nHash = Get_14097DF40(pObject, tIt, "value");
    unsigned int nValue = tValue.nHash;
    Control_14097DF40* pControl = new Control_14097DF40(szName, nValue);
    pResult->pObject = &pControl->tObject;
    pResult->pControl = pControl;
    return pResult;
}
