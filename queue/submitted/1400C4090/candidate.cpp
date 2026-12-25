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

    double GetDouble() const;   // 0x00000001400C4D20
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
// iblis: differs the member function that returns an iterator, with the pointer to its result written out, so that one iterator is filled each time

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

__forceinline void Find(JsonObject* pObject, const char* szName, It& tOut)
{
    FindMember(pObject, &tOut.p, szName);
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

// A member's value, looked at as an object of its own.
struct EntryRef
{
    JsonObject* pObject;
    explicit EntryRef(JsonValue& tValue) : pObject(reinterpret_cast<JsonObject*>(&tValue)) {}
};

// How a controller vibration effect runs.
struct Vibration_1400C4090
{
    float fLength;                          // 0x00
    float fDecayLength;                     // 0x04
    int nLowFrequencyPriority;              // 0x08
    float fLowFrequencyIntensity;           // 0x0C
    int nHighFrequencyPriority;             // 0x10
    float fHighFrequencyIntensity;          // 0x14
};

// Reads the vibration effect called szName; what the entry doesn't give keeps its value.
// 0x00000001400C4090
void sub_00000001400C4090(JsonObject** ppObject, const char* szName, Vibration_1400C4090* pVibration)
{
    It tMember;
    Find(*ppObject, szName, tMember);
    if (tMember != MemberEnd(*ppObject))
    {
        EntryRef tRef(tMember->value);
        Find(tRef.pObject, "length", tMember);
        if (tMember != MemberEnd(tRef.pObject))
            pVibration->fLength = static_cast<float>(tMember->value.GetDouble());
        Find(tRef.pObject, "decayLength", tMember);
        if (tMember != MemberEnd(tRef.pObject))
            pVibration->fDecayLength = static_cast<float>(tMember->value.GetDouble());
        Find(tRef.pObject, "lowFrequencyPriority", tMember);
        if (tMember != MemberEnd(tRef.pObject))
            pVibration->nLowFrequencyPriority = tMember->value.n.nInt;
        Find(tRef.pObject, "lowFrequencyIntensity", tMember);
        if (tMember != MemberEnd(tRef.pObject))
            pVibration->fLowFrequencyIntensity = static_cast<float>(tMember->value.GetDouble());
        Find(tRef.pObject, "highFrequencyPriority", tMember);
        if (tMember != MemberEnd(tRef.pObject))
            pVibration->nHighFrequencyPriority = tMember->value.n.nInt;
        Find(tRef.pObject, "highFrequencyIntensity", tMember);
        if (tMember != MemberEnd(tRef.pObject))
            pVibration->fHighFrequencyIntensity = static_cast<float>(tMember->value.GetDouble());
    }
}
