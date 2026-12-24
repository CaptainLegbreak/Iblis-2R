// RapidJSON (MIT): GenericValue::GetDouble
namespace
{
struct JsonValue
{
    enum
    {
        kIntFlag    = 0x0020,
        kUintFlag   = 0x0040,
        kInt64Flag  = 0x0080,
        kDoubleFlag = 0x0200,
    };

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

    __declspec(noinline) double GetDouble() const;
};

// Its body, so that the registers it leaves alone are known.
// 0x00000001400DC530
__declspec(noinline) double JsonValue::GetDouble() const
{
    if ((flags & kDoubleFlag) != 0) return n.d;
    if ((flags & kIntFlag) != 0)    return n.i;
    if ((flags & kUintFlag) != 0)   return n.u;
    if ((flags & kInt64Flag) != 0)  return static_cast<double>(n.i64);
    return static_cast<double>(n.u64);
}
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It Find(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
static __forceinline bool Same(It t, JsonObject* p) { return t == MemberEnd(p); }

struct Wave_14070D720
{
    float fAmplitude;                       // 0x00
    long long nPeriod;                      // 0x08, nanoseconds
    long long nTimeOffset;                  // 0x10
};
static __forceinline bool Read(JsonObject* const& pObject, const char* szName, float& fValue)
{
    It t = Find(pObject, szName);
    if (t == MemberEnd(pObject))
        return false;
    fValue = (float)t->value.GetDouble();
    return true;
}

// Reads a wave's amplitude (kept when missing), period and time offset (seconds, 0 when missing).
// 0x000000014070D720
void sub_000000014070D720(Wave_14070D720* pWave, JsonObject* const* ppObject)
{
    float fPeriod = 0.0f;
    float fTimeOffset = 0.0f;
    JsonObject* pHere;
    {
        It t = Find(*ppObject, "amplitude");
        pHere = *ppObject;
        if (!(t == MemberEnd(*ppObject)))
            pWave->fAmplitude = (float)t->value.GetDouble();
    }
    {
        It t = Find(pHere, "period");
        pHere = *ppObject;
        if (!(t == MemberEnd(pHere)))
            fPeriod = (float)t->value.GetDouble();
    }
    {
        It t = Find(pHere, "timeOffset");
        pHere = *ppObject;
        if (!(t == MemberEnd(pHere)))
            fTimeOffset = (float)t->value.GetDouble();
    }
    pWave->nPeriod = (long long)(fPeriod * 1000000000.0f);
    pWave->nTimeOffset = (long long)(fTimeOffset * 1000000000.0f);
}
