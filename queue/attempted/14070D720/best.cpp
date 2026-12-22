struct JsonValue
{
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

    double GetDouble() const;   // 0x00000001400DC530
};

struct JsonMember
{
    JsonValue name;             // +0x00
    JsonValue value;            // +0x10
};

struct JsonObject
{
    unsigned int nSize;                 // +0x00
    unsigned int nCapacity;             // +0x04
    unsigned long long nMembers;        // +0x08: member array in the low 48 bits, flags above
};

struct JsonIterator
{
    JsonMember* ptr;
    JsonIterator() {}
    explicit JsonIterator(JsonMember* p) : ptr(p) {}
    JsonIterator(const JsonIterator& it) : ptr(it.ptr) {}
    JsonIterator& operator=(const JsonIterator& it) { ptr = it.ptr; return *this; }
    bool operator==(const JsonIterator& that) const { return ptr == that.ptr; }
    bool operator!=(const JsonIterator& that) const { return ptr != that.ptr; }
    JsonMember* operator->() const { return ptr; }
};
JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470
struct JsonRef_14070D720
{
    JsonObject* pObject;
    JsonRef_14070D720(const JsonRef_14070D720& other) : pObject(other.pObject) {}
    JsonIterator End() const { return JsonIterator(&reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull)[pObject->nSize]); }
};
inline bool ReadFloat_14070D720(const JsonRef_14070D720& tJson, const void* pName, float* pOut)
{
    JsonIterator tOut;
    JsonIterator it(*reinterpret_cast<JsonIterator*>(sub_0000000140069470(tJson.pObject, &tOut.ptr, pName)));
    if (it == tJson.End())
        return false;
    *pOut = (float)it->value.GetDouble();
    return true;
}

struct Wave_14070D720
{
    float fAmplitude;
    long long nPeriod;       // nanoseconds
    long long nTimeOffset;   // nanoseconds
};

// Reads a wave's amplitude (kept when missing), period and time offset (seconds, 0 when missing) from JSON.
// 0x000000014070D720
void sub_000000014070D720(Wave_14070D720* pWave, const JsonRef_14070D720* pJson)
{
    float fPeriod = 0.0f;
    float fTimeOffset = 0.0f;
    ReadFloat_14070D720(*pJson, "amplitude", &pWave->fAmplitude);
    ReadFloat_14070D720(*pJson, "period", &fPeriod);
    ReadFloat_14070D720(*pJson, "timeOffset", &fTimeOffset);
    pWave->nPeriod = (long long)(fPeriod * 1000000000.0f);
    pWave->nTimeOffset = (long long)(fTimeOffset * 1000000000.0f);
}
