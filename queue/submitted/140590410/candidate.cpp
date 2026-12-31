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

    bool IsString() const { return (flags >> 10) & 1; }
    const char* GetString() const { return (flags & 0x1000) ? (const char*)this : (const char*)(*(const unsigned long long*)pad08 & 0xFFFFFFFFFFFFull); }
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
    bool operator!=(const It& o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
static __forceinline It Find(JsonObject* pObject, const void* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}

struct Record
{
    unsigned int nState;                    // 0x00
    float fWeight;                          // 0x04
    float fCooldownMin;                     // 0x08
    float fCooldownMax;                     // 0x0C
    void* p10;                              // 0x10

    Record() : nState(0x811C9DC5), fWeight(1.0f), fCooldownMin(0.0f), fCooldownMax(0.0f), p10(nullptr) {}
    Record(const Record& t) : nState(t.nState), fWeight(t.fWeight), fCooldownMin(t.fCooldownMin), fCooldownMax(t.fCooldownMax), p10(t.p10) {}
};
struct Array
{
    Record* data;                           // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;

    __forceinline Record& EmplaceBack();
};
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Non-original explicit virtual-table view preserves the proven allocator ABI.
// 0x00000001405941F0
static __declspec(noinline) void sub_00000001405941F0(Array* self, unsigned long long required)
{
 if(required>self->capacity) {
  auto capacity=(self->capacity>>1)+self->capacity;
  if(capacity<required) capacity=required;
  self->capacity=capacity;
  auto a=sub_0000000140B3AC60();
  auto data=static_cast<Record*>(a->pVtbl->Alloc(a,capacity*24,16));
  auto out=data;
  Record* p=self->data; Record* end=self->data+self->size;
  while(p!=end) { ::new ((void*)out) Record(*p); ++p; ++out; }
  if(!self->notOwned) {
   auto old=self->data;
   auto alloc=sub_0000000140B3AC60();
   alloc->pVtbl->Free(alloc,old);
  }
  self->data=data;
  self->notOwned=0;
 }
}
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static inline unsigned char Lower(unsigned char c) { return (unsigned char)(c - 'A') <= 25 ? c + 32 : c; }
static inline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText ? sub_00000001400C5D90(szText + 1, (nHash ^ Lower(*szText)) * 0x1000193) : nHash;
}
struct Hash
{
    unsigned int nValue;
    Hash() : nValue(0x811C9DC5) {}
    explicit Hash(const char* szText) : nValue(0x811C9DC5) { nValue = HashText(szText, nValue); }
    Hash(const Hash& o) : nValue(o.nValue) {}
};
static __forceinline It Find2(JsonObject* pObject, const void* szName)
{
    JsonMember* pSlot;
    return It(*FindMember(pObject, &pSlot, szName));
}
// 0x00000001405945A0
static __declspec(noinline) bool sub_00000001405945A0(JsonObject** ppObject, const void* pName, unsigned int* pHash)
{
    It tFound = Find2(*ppObject, pName);
    if (!(tFound == MemberEnd(*ppObject)) && tFound->value.IsString())
    {
        *pHash = Hash(tFound->value.GetString()).nValue;
        return true;
    }
    return false;
}
__forceinline Record& Array::EmplaceBack()
{
    if (size == capacity)
        sub_00000001405941F0(this, capacity + 1);
    Record* const p = new (data + size) Record();
    ++size;
    return *p;
}
struct JsonObject_140675930
{
    JsonObject* p;                          // 0x00
};
static __forceinline float GetFloat2(const JsonValue* p) { const double f = GetDouble(p); return static_cast<float>(f); }
static __forceinline float GetFloat(const JsonValue& t) { return static_cast<float>(GetDouble(&t)); }
static __forceinline void ReadFloat(const JsonObject_140675930& tObject, const char* szName, float* pValue)
{
    const It it = Find(tObject.p, szName);
    if (it != MemberEnd(tObject.p))
        *pValue = GetFloat2(&it->value);
}
struct SoundSet_140590160
{
    Array tOptions;                         // 0x00
    char pad18[0x60];                       // 0x18
    float fFirstDelayMin;                   // 0x78
    float fFirstDelayMax;                   // 0x7C
    float fSubsequentDelayMin;              // 0x80
    float fSubsequentDelayMax;              // 0x84
};

// Reads the idle fidgets of a unit: the states to pick from, each with its weight and cooldown, and the delays.
// __restrict, with its proof: the only caller is 0x0000000140590160 (0x1405901AF, 0x1405901F9, 0x140590243, 0x14059028D),
// which passes the address of a temporary JsonObject of its own ([rbp+48h]) and, as the set, a part of the component that
// the registry returned; the temporary lies on that caller's stack, so no store into the set can reach it.
// 0x0000000140590410
void sub_0000000140590410(SoundSet_140590160* pSet, const JsonObject_140675930& __restrict tObject)
{
    SoundSet_140590160* const pParameter = pSet;   // through a local, which leaves the parameter's home slot to the locals
    SoundSet_140590160* const pF = pParameter;
    const It itOptions = Find(tObject.p, "options");
    const It itCopy = itOptions;
    if (itCopy != MemberEnd(tObject.p))
    {
        const JsonValue& tArray = itOptions->value;
        sub_00000001405941F0(&pF->tOptions, tArray.Size());
        for (JsonValue *p = tArray.Begin(), *pEnd = tArray.End(); p != pEnd; ++p)
        {
            Record& tRecord = pF->tOptions.EmplaceBack();
            JsonObject* pOption = reinterpret_cast<JsonObject*>(p);
            const JsonObject_140675930 t = { pOption };
            sub_00000001405945A0(&pOption, "stateName", &tRecord.nState);
            ReadFloat(t, "weight", &tRecord.fWeight);
            ReadFloat(t, "cooldownMin", &tRecord.fCooldownMin);
            ReadFloat(t, "cooldownMax", &tRecord.fCooldownMax);
        }
    }
    ReadFloat(tObject, "firstFidgetDelayMin", &pF->fFirstDelayMin);
    ReadFloat(tObject, "firstFidgetDelayMax", &pF->fFirstDelayMax);
    ReadFloat(tObject, "subsequentFidgetDelayMin", &pF->fSubsequentDelayMin);
    ReadFloat(tObject, "subsequentFidgetDelayMax", &pF->fSubsequentDelayMax);
}
