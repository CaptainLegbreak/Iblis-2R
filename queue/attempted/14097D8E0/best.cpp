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
struct JsonValue_14097D8E0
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
    bool IsUint() const { return (Flags() & 0x40) != 0; }
};
struct JsonMember
{
    JsonValue_14097D8E0 tName;                    // 0x00
    JsonValue_14097D8E0 value;                   // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08: member array in the low 48 bits, flags above
};
JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470

inline JsonMember* End_14097D8E0(JsonObject* pObject)
{
    return (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
}

// The members' iterator, as FindMember returns it.
struct JsonIterator_14097D8E0
{
    JsonMember* pMember;

    JsonIterator_14097D8E0() {}
    explicit JsonIterator_14097D8E0(JsonMember* p) : pMember(p) {}
    bool operator!=(const JsonIterator_14097D8E0& other) const { return pMember != other.pMember; }
    JsonMember* operator->() const { return pMember; }
};
inline JsonIterator_14097D8E0 MemberEnd_14097D8E0(JsonObject* pObject)
{
    return JsonIterator_14097D8E0(End_14097D8E0(pObject));
}
inline JsonIterator_14097D8E0 Find_14097D8E0(JsonObject* pObject, JsonIterator_14097D8E0* pStorage, const char* szName)
{
    return *(JsonIterator_14097D8E0*)sub_0000000140069470(pObject, (JsonMember**)pStorage, szName);
}

// The member's text, or null when there is none or it isn't a string.
inline const char* GetString_14097D8E0(JsonObject* pObject, JsonIterator_14097D8E0& tIt, const char* szName)
{
    JsonIterator_14097D8E0 tFound = Find_14097D8E0(pObject, &tIt, szName);
    if (tFound != MemberEnd_14097D8E0(pObject) && tFound->value.IsString())
        return tFound->value.GetString();
    return nullptr;
}

inline unsigned int Get_14097D8E0(JsonObject* pObject, JsonIterator_14097D8E0& tIt, const char* szName)
{
    JsonIterator_14097D8E0 tFound = Find_14097D8E0(pObject, &tIt, szName);
    if (tFound != MemberEnd_14097D8E0(pObject) && tFound->value.IsUint())
        return tFound->value.data.nUint;
    return 0;
}

struct String_14057C5C0;
String_14057C5C0* sub_000000014057C5C0(String_14057C5C0* pString, const char* pText);   // 0x000000014057C5C0
struct Name_14097D8E0
{
    unsigned char aData[0x30];

    __forceinline Name_14097D8E0(const char* szText) { sub_000000014057C5C0((String_14057C5C0*)this, szText); }
};

// A named parameter.
struct Parameter_14097D8E0
{
    virtual void Slot0();   // 0x000000014097C7D0
    virtual void Slot1();   // 0x000000014097E650
    Name_14097D8E0 sName;                         // 0x08

    __forceinline Parameter_14097D8E0(const char* szName) : sName(szName) {}
};
struct TypedParameter_14097D8E0 : Parameter_14097D8E0
{
    unsigned int value; // 0x38

    __forceinline TypedParameter_14097D8E0(const char* szName, unsigned int value_) : Parameter_14097D8E0(szName), value(value_) {}
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0

// The shared pointer's reference counts.
struct RefCount_14097D8E0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_14097D8E0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};
// The control block with the object in place.
struct Control_14097D8E0 : RefCount_14097D8E0
{
    TypedParameter_14097D8E0 tObject;             // 0x10

    __forceinline Control_14097D8E0(const char* const& szName, const unsigned int& value) : RefCount_14097D8E0(g_00000001417320F0), tObject(szName, value) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct Shared_14097D8E0
{
    Parameter_14097D8E0* pObject;                 // 0x00
    RefCount_14097D8E0* pControl;                 // 0x08
};

// Makes the parameter that a JSON object with "parameterName" and "value" describes.
// 0x000000014097D8E0
Shared_14097D8E0* sub_000000014097D8E0(Shared_14097D8E0* pResult, JsonObject* pObject)
{
    JsonIterator_14097D8E0 tIt;
    const char* szName = GetString_14097D8E0(pObject, tIt, "parameterName");
    struct W_value_1 { unsigned int v; }; W_value_1 w_value; w_value.v = Get_14097D8E0(pObject, tIt, "value"); unsigned int value = w_value.v;
    struct W_pControl_1 { Control_14097D8E0* v; }; W_pControl_1 w_pControl; w_pControl.v = new Control_14097D8E0(szName, value);
    pResult->pObject = &w_pControl.v->tObject;
    pResult->pControl = w_pControl.v;
    return pResult;
}
