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
// iblis: differs the member function with the address of its result written out

inline JsonMember* End_14090B170(JsonObject* pObject)
{
    return (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
}

// The members' iterator, as FindMember returns it.
struct JsonIterator_14090B170
{
    JsonMember* pMember;

    JsonIterator_14090B170() {}
    explicit JsonIterator_14090B170(JsonMember* p) : pMember(p) {}
    bool operator!=(const JsonIterator_14090B170& other) const { return pMember != other.pMember; }
    JsonMember* operator->() const { return pMember; }
};
inline JsonIterator_14090B170 MemberEnd_14090B170(JsonObject* pObject)
{
    return JsonIterator_14090B170(End_14090B170(pObject));
}
inline JsonIterator_14090B170 Find_14090B170(JsonObject* pObject, JsonIterator_14090B170* pStorage, const char* szName)
{
    return *(JsonIterator_14090B170*)FindMember(pObject, (JsonMember**)pStorage, szName);
}

// The member's text, or null when there is none or it isn't a string.
inline const char* GetString_14090B170(JsonObject* pObject, JsonIterator_14090B170& tIt, const char* szName)
{
    JsonIterator_14090B170 tFound = Find_14090B170(pObject, &tIt, szName);
    if (tFound != MemberEnd_14090B170(pObject) && tFound->value.IsString())
        return tFound->value.GetString();
    return nullptr;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct ToText_14090B170
{
    String_1400357E0 operator()(const JsonValue& tValue) const;   // 0x00000001401F2800
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct String_1401F2B60;
struct StringView_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
struct Text_14090B170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    __forceinline Text_14090B170() { pData = aBuffer; nSize = 0; *pData = 0; nCapacity = 0x800000000000003Full; }
    __forceinline Text_14090B170(const Text_14090B170& t) { sub_00000001401F2B60((String_1401F2B60*)this, (const StringView_1401F2B60*)&t); }
    __forceinline ~Text_14090B170()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_14050DBB0;
String_14050DBB0* sub_000000014050DBB0(String_14050DBB0* pString, const char* pText);   // 0x000000014050DBB0
struct Name_14090B170
{
    unsigned char aData[0x30];

    __forceinline Name_14090B170(const char* szText) { sub_000000014050DBB0((String_14050DBB0*)this, szText); }
};

// A named parameter.
struct Parameter_14090B170
{
    virtual void Slot0();   // 0x0000000140909DB0
    Name_14090B170 sName;                   // 0x08

    __forceinline Parameter_14090B170(const char* szName) : sName(szName) {}
};
struct TextParameter_14090B170 : Parameter_14090B170
{
    void Slot0() override;   // 0x000000014090BAB0
    Text_14090B170 sValue;                  // 0x38

    __forceinline TextParameter_14090B170(const char* szName, const Text_14090B170& sValue_) : Parameter_14090B170(szName), sValue(sValue_) {}
};

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

// The shared pointer's reference counts.
struct RefCount_14090B170
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_14090B170(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};
// The control block with the object in place.
struct Control_14090B170 : RefCount_14090B170
{
    TextParameter_14090B170 tObject;             // 0x10

    __forceinline Control_14090B170(const char* const& szName, const Text_14090B170& value) : RefCount_14090B170(g_0000000141645AF8), tObject(szName, value) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct Shared_14090B170
{
    Parameter_14090B170* pObject;                 // 0x00
    RefCount_14090B170* pControl;                 // 0x08
};

// Makes the parameter that a JSON object with "parameterName" and "value" describes; the value is kept as its text.
// 0x000000014090B170
Shared_14090B170* sub_000000014090B170(Shared_14090B170* pResult, JsonObject* pObject)
{
    JsonIterator_14090B170 tIt;
    const char* szName = GetString_14090B170(pObject, tIt, "parameterName");
    Text_14090B170 sValue;
    JsonIterator_14090B170 tFound = Find_14090B170(pObject, &tIt, "value");
    if (tFound != MemberEnd_14090B170(pObject) && tFound->value.IsString())
        reinterpret_cast<String_14007A040&>(sValue).MoveFrom(reinterpret_cast<String_14007A040&>(static_cast<String_1400357E0&&>((*static_cast<const ToText_14090B170*>(nullptr))(tFound->value))));
    else
        reinterpret_cast<String_1400357E0&>(sValue).assign(nullptr, 0);
    Control_14090B170* pControl = new Control_14090B170(szName, sValue);
    pResult->pObject = &pControl->tObject;
    pResult->pControl = pControl;
    return pResult;
}
