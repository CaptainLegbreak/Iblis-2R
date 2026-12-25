// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union
    {
        union
        {
            int nInt;
            unsigned int nUint;
            double dDouble;
        } n;                                // 0x00
        char aShort[14];
        struct
        {
            unsigned long long nLength;
            unsigned long long nPointer;    // 0x08: the text in the low 48 bits
        };
        struct
        {
            unsigned short aPad[7];
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    bool IsString() const { return (nFlags >> 10) & 1; }
    bool GetBool() const { return nFlags == 10; }
    const char* GetString() const { return (nFlags & 0x1000) ? aShort : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
    // iblis: differs the member function with the address of its result written out

// The iterator over an object's members.
struct It
{
    JsonMember* p;
    It() {}
    explicit It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(It o) const { return p != o.p; }
    bool operator==(const It& o) const { return p == o.p; }
    JsonMember* operator->() const { return p; }
};

__forceinline void Find(JsonObject* pObject, const char* szName, JsonMember*& pOut)
{
    FindMember(pObject, &pOut, szName);
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

// A member's value, looked at as an object of its own.
struct EntryRef
{
    JsonObject* pObject;
    explicit EntryRef(JsonValue& tValue) : pObject(reinterpret_cast<JsonObject*>(&tValue)) {}
};

// How the triggers of the controller resist: the mode picks what the three bytes mean.
struct TriggerParams_1400C4450
{
    unsigned int nMode;                     // 0x00
    char aUnk04[4];
    unsigned char nStartPosition;           // 0x08
    unsigned char nEndPosition;             // 0x09
    unsigned char nStrength;                // 0x0A
};

// Reads the entry's "TriggerParams"; the bytes it doesn't give keep their value. The second parameter only lends its slot to
// the lookups (the original's one caller leaves it unset).
// 0x00000001400C4450
void sub_00000001400C4450(JsonObject* pObject, JsonMember* pMember, TriggerParams_1400C4450* pParams)
{
    Find(pObject, "TriggerParams", pMember);
    if (It(pMember) != MemberEnd(pObject))
    {
        EntryRef tRef(pMember->value);
        unsigned int nMode = 0;
        Find(tRef.pObject, "mode", pMember);
        if (It(pMember) != MemberEnd(tRef.pObject))
            nMode = pMember->value.n.nUint;
        pParams->nMode = nMode;
        if (nMode == 2)
        {
            Find(tRef.pObject, "wpnStartPosition", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nStartPosition = static_cast<unsigned char>(pMember->value.n.nUint);
            Find(tRef.pObject, "wpnEndPosition", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nEndPosition = static_cast<unsigned char>(pMember->value.n.nUint);
            Find(tRef.pObject, "wpnStrength", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nStrength = static_cast<unsigned char>(pMember->value.n.nUint);
        }
        else if (nMode == 3)
        {
            Find(tRef.pObject, "vbrStartPosition", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nStartPosition = static_cast<unsigned char>(pMember->value.n.nUint);
            Find(tRef.pObject, "vbrFrequency", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nStrength = static_cast<unsigned char>(pMember->value.n.nUint);
            Find(tRef.pObject, "vbrStrength", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nEndPosition = static_cast<unsigned char>(pMember->value.n.nUint);
        }
        else if (nMode == 1)
        {
            Find(tRef.pObject, "fbkStartPosition", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nStartPosition = static_cast<unsigned char>(pMember->value.n.nUint);
            Find(tRef.pObject, "fbkStrength", pMember);
            if (It(pMember) != MemberEnd(tRef.pObject) && pMember->value.IsUint())
                pParams->nEndPosition = static_cast<unsigned char>(pMember->value.n.nUint);
        }
    }
}
