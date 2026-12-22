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
            long long nInt64;
            unsigned long long nUint64;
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

    double GetDouble() const;   // 0x00000001400DC530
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470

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

// 0x00000001400DC530
__declspec(noinline) double JsonValue::GetDouble() const
{
    if (nFlags & 0x200)
        return n.dDouble;
    if (nFlags & 0x20)
        return n.nInt;
    if (nFlags & 0x40)
        return n.nUint;
    if (nFlags & 0x80)
        return static_cast<double>(n.nInt64);
    return static_cast<double>(n.nUint64);
}

__forceinline void Find(JsonObject* const& pObject, const char* szName, It& tOut)
{
    FindMember(pObject, &tOut.p, szName);
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }


extern "C" float cosf(float fValue);

// How the controller picks its target, twelve sets.
struct TargetAcquisition_1400E9FA0
{
    float aRangeCosine[12];                      // 0x00
    int aRangeCalc[12];                         // 0x30
    float aDistance[12];                     // 0x60
    int aDistanceCalc[12];                         // 0x90
    float aWeightScale[12];                     // 0xC0
    int aWeightScaleCalc[12];                         // 0xF0
};

// Reads one set; what is out of range keeps its value.
// 0x00000001400E9FA0
void sub_00000001400E9FA0(JsonObject** ppObject, TargetAcquisition_1400E9FA0* pTargets, int nIndex)
{
    It tMember;
    float fAngle = 0.0f;
    Find(*ppObject, "targetAcquisitionRange", tMember);
    if (tMember != MemberEnd(*ppObject))
        fAngle = static_cast<float>(tMember->value.GetDouble());
    pTargets->aRangeCosine[nIndex] = cosf(fAngle * 0.5f * 3.14159265f / 180.0f);
    int nRangeCalc = 0;
    Find(*ppObject, "targetAcquisitionRangeCalc", tMember);
    if (tMember != MemberEnd(*ppObject) && tMember->value.IsInt())
        nRangeCalc = tMember->value.n.nInt;
    if (nRangeCalc >= 0 && nRangeCalc < 3)
        pTargets->aRangeCalc[nIndex] = nRangeCalc;
    Find(*ppObject, "targetAcquisitionDistance", tMember);
    if (tMember != MemberEnd(*ppObject))
        pTargets->aDistance[nIndex] = static_cast<float>(tMember->value.GetDouble());
    int nDistanceCalc = 0;
    Find(*ppObject, "targetAcquisitionDistanceCalc", tMember);
    if (tMember != MemberEnd(*ppObject) && tMember->value.IsInt())
        nDistanceCalc = tMember->value.n.nInt;
    if (nDistanceCalc >= 0 && nDistanceCalc < 3)
        pTargets->aDistanceCalc[nIndex] = nDistanceCalc;
    Find(*ppObject, "targetAcquisitionWeightScale", tMember);
    if (tMember != MemberEnd(*ppObject))
        pTargets->aWeightScale[nIndex] = static_cast<float>(tMember->value.GetDouble());
    int nWeightScaleCalc = 0;
    Find(*ppObject, "targetAcquisitionWeightScaleCalc", tMember);
    if (tMember != MemberEnd(*ppObject) && tMember->value.IsInt())
        nWeightScaleCalc = tMember->value.n.nInt;
    if (nWeightScaleCalc == 0 || nWeightScaleCalc == 1)
        pTargets->aWeightScaleCalc[nIndex] = nWeightScaleCalc;
}
