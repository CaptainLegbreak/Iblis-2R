// iblis: std:c++17
#include <cstring>
#include <new>
extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nBytes);
#pragma intrinsic(memcmp, strlen)

struct JsonValue
{
    enum
    {
        kIntFlag = 0x0020,
        kUintFlag = 0x0040,
        kInt64Flag = 0x0080,
        kDoubleFlag = 0x0200,
    };

    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                                    // 0x00
    char pad08[6];                          // 0x08
    unsigned short flags;                   // 0x0E

    __forceinline unsigned int Size() const { return n.u; }
    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(pad08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + Size(); }

};
// The verified body of 0x00000001400C4D20, here because the caller was compiled knowing it (LTCG).
// 0x00000001400C4D20
static __declspec(noinline) double GetDouble(const JsonValue* pValue)
// iblis: differs the member function with its object written out
{
    if ((pValue->flags & JsonValue::kDoubleFlag) != 0) return pValue->n.d;
    if ((pValue->flags & JsonValue::kIntFlag) != 0) return pValue->n.i;
    if ((pValue->flags & JsonValue::kUintFlag) != 0) return pValue->n.u;
    if ((pValue->flags & JsonValue::kInt64Flag) != 0) return static_cast<double>(pValue->n.i64);
    return static_cast<double>(pValue->n.u64);
}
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
// The verified bodies of 0x0000000140066B50 and 0x0000000140066420, here because the caller was compiled knowing them (LTCG).
struct String_140066B50
{
    union
    {
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nPad;              // 0x04
            unsigned long long nPointer;    // 0x08 (low 48 bits)
        };
        struct
        {
            char aInline[0x0D];             // 0x00
            signed char nInlineSpare;       // 0x0D
            unsigned short wFlags;          // 0x0E
        };
    };

    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};
// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x0000000140066B50
static __declspec(noinline) bool sub_0000000140066B50(const String_140066B50* pLeft, const String_140066B50* pRight)
{
    unsigned int nLength = pLeft->GetLength();
    if (nLength != pRight->GetLength())
        return false;
    const char* pLeftData = pLeft->GetData();
    const char* pRightData = pRight->GetData();
    if (pLeftData == pRightData)
        return true;
    return memcmp(pLeftData, pRightData, nLength) == 0;
}
struct Member_140066420
{
    String_140066B50 tName;                 // 0x00
    String_140066B50 tValue;                // 0x10
};
class ConstIterator_140066420;
class Iterator_140066420
{
public:
    explicit Iterator_140066420(Member_140066420* p) : pMember(p) {}
    Iterator_140066420(const Iterator_140066420& o) : pMember(o.pMember) {}
    Iterator_140066420& operator++() { ++pMember; return *this; }
    bool operator!=(ConstIterator_140066420 tOther) const;
    Member_140066420* operator->() const { return pMember; }

    Member_140066420* pMember;
};
class ConstIterator_140066420
{
public:
    ConstIterator_140066420(const Iterator_140066420& o) : pMember(o.pMember) {}
    const Member_140066420* pMember;
};
inline bool Iterator_140066420::operator!=(ConstIterator_140066420 tOther) const { return pMember != tOther.pMember; }
struct Members_140066420
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    Member_140066420* Get() const { return (Member_140066420*)(nMembers & 0xFFFFFFFFFFFFull); }
};
static __forceinline void FindMemberByName(Members_140066420* pObject, void* pOut, const String_140066B50& tName)
{
    Iterator_140066420& tMember = *static_cast<Iterator_140066420*>(pOut);
    tMember.pMember = pObject->Get();
    for (; tMember != Iterator_140066420(pObject->Get() + pObject->nCount); ++tMember)
        if (sub_0000000140066B50(&tName, &tMember->tName))
            break;
}
// Finds the member with the given name, or returns the end of the members.
// 0x0000000140066420
static __declspec(noinline) JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName)
// iblis: differs the member function with the address of its result written out
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)szName;
    tName.nLength = (unsigned int)strlen(static_cast<const char*>(static_cast<const void*>(szName)));
    FindMemberByName(reinterpret_cast<Members_140066420*>(pObject), ppOut, tName);
    return ppOut;
}
struct It
{
    JsonMember* p;

    It() {}
    explicit It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
static __forceinline float GetFloat2(const JsonValue* p) { const double f = GetDouble(p); return static_cast<float>(f); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    JsonObject* p;                          // 0x00

    __forceinline JsonObject_140675930(JsonObject* pObject) : p(pObject) {}
    __forceinline JsonObject_140675930(const JsonObject_140675930& o) : p(o.p) {}
};
static __forceinline bool ReadFloat(const JsonObject_140675930& tObject, It& it, const char* szName, float* pValue)
{
    FindMember(tObject.p, &it.p, szName);
    const It tEnd = MemberEnd(tObject.p);
    if (it != tEnd)
    {
        // placement new: the value goes to storage that nothing else points at, so the object is not read again after it
        new (pValue) float(GetFloat2(&it->value));
        return true;
    }
    return false;
}
static __forceinline int GetInt(const JsonObject_140675930& tObject, It& it, const char* szName)
{
    int n = 0;
    FindMember(tObject.p, &it.p, szName);
    const It tEnd = MemberEnd(tObject.p);
    if (it != tEnd)
        n = it->value.n.i;
    return n;
}
static __forceinline bool GetEnum(const JsonObject_140675930& tObject, It& it, const char* szName, int nCount, int& n)
{
    n = 0;
    FindMember(tObject.p, &it.p, szName);
    const It tEnd = MemberEnd(tObject.p);
    if (it != tEnd)
    {
        n = it->value.n.i;
        if (n < 0)
            return false;
        if (n >= nCount)
            return false;
    }
    return true;
}
extern "C" __declspec(noalias) float cosf(float fValue);

// How the controller picks its target, twelve sets.
struct TargetAcquisition_1400D25E0
{
    float aRangeCosine[12];                 // 0x00
    int aRangeCalc[12];                     // 0x30
    float aDistance[12];                    // 0x60
    int aDistanceCalc[12];                  // 0x90
    float aWeightScale[12];                 // 0xC0
    int aWeightScaleCalc[12];               // 0xF0
};

// The verified body of 0x00000001400D25E0, here because the caller was compiled knowing it (LTCG).
// Reads one set; what is out of range keeps its value.
// 0x00000001400D25E0
static __declspec(noinline) void sub_00000001400D25E0(const JsonObject_140675930& tObject, TargetAcquisition_1400D25E0* pTargets, int nIndex)
{
    It tMember;
    float fAngle = 0.0f;
    FindMember(tObject.p, &tMember.p, "targetAcquisitionRange");
    if (tMember != MemberEnd(tObject.p))
        fAngle = GetFloat2(&tMember->value);
    new (&pTargets->aRangeCosine[nIndex]) float(cosf(fAngle * 0.5f * 3.14159265f / 180.0f));
    int nRangeCalc;
    if (GetEnum(tObject, tMember, "targetAcquisitionRangeCalc", 3, nRangeCalc))
        pTargets->aRangeCalc[nIndex] = nRangeCalc;
    ReadFloat(tObject, tMember, "targetAcquisitionDistance", &pTargets->aDistance[nIndex]);
    int nDistanceCalc;
    if (GetEnum(tObject, tMember, "targetAcquisitionDistanceCalc", 3, nDistanceCalc))
        pTargets->aDistanceCalc[nIndex] = nDistanceCalc;
    ReadFloat(tObject, tMember, "targetAcquisitionWeightScale", &pTargets->aWeightScale[nIndex]);
    const int nWeightScaleCalc = GetInt(tObject, tMember, "targetAcquisitionWeightScaleCalc");
    if (nWeightScaleCalc >= 0 && nWeightScaleCalc < 2)
        pTargets->aWeightScaleCalc[nIndex] = nWeightScaleCalc;
}
static __forceinline JsonObject_140675930 GetObject(JsonValue& t) { JsonObject* const p = reinterpret_cast<JsonObject*>(&t);
    return JsonObject_140675930(p); }
static __forceinline void ReadSet(const JsonObject_140675930& tObject, const char* szName, TargetAcquisition_1400D25E0* pTargets, int nIndex)
{
    JsonObject* const pObject = tObject.p;
    It it;
    FindMember(pObject, &it.p, szName);
    const It itCopy = it;
    const It tEnd = MemberEnd(pObject);
    if (itCopy != tEnd)
    {
        const JsonObject_140675930 tSet = GetObject(it->value);
        sub_00000001400D25E0(tSet, pTargets, nIndex);
    }
}

// Reads how the controller picks its target: one set for each kind of target, and the monster's own for a given class.
// 0x00000001400D2800
void sub_00000001400D2800(const JsonObject_140675930& tObject, TargetAcquisition_1400D25E0* pTargets, int nClass)
{
    ReadSet(tObject, "Player", pTargets, 0);
    if (nClass >= 0)
    {
        It it;
        FindMember(tObject.p, &it.p, "MonsterPerClass");
        if (it != MemberEnd(tObject.p))
        {
            const JsonValue& tArray = it->value;
            int n = 0;
            for (JsonValue *p = tArray.Begin(), *pEnd = tArray.End(); p != pEnd; ++p)
            {
                if (nClass == n)
                {
                    sub_00000001400D25E0(GetObject(*p), pTargets, 1);
                    sub_00000001400D25E0(GetObject(*p), pTargets, 10);
                    break;
                }
                ++n;
            }
        }
    }
    else
        ReadSet(tObject, "Monster", pTargets, 1);
    ReadSet(tObject, "Object", pTargets, 2);
    ReadSet(tObject, "Item", pTargets, 3);
    ReadSet(tObject, "RoomTile", pTargets, 4);
    ReadSet(tObject, "NPC", pTargets, 5);
    ReadSet(tObject, "Corpse", pTargets, 6);
    ReadSet(tObject, "Pet", pTargets, 7);
    ReadSet(tObject, "Ally", pTargets, 8);
    ReadSet(tObject, "PlayerCorpse", pTargets, 9);
}
