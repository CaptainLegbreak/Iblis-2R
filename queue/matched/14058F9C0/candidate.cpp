// Reads which missiles an entity replaces: the component's reflected members first, then the ids of the list.
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_14058F9C0;
struct JsonIterator_14058F9C0;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_14058F9C0 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_14058F9C0 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    bool IsString() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 10) & 1; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonMember_14058F9C0* Members() const { return reinterpret_cast<const JsonMember_14058F9C0*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* end() const { return begin() + nSize; }
};
struct JsonMember_14058F9C0
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_14058F9C0
{
    const JsonMember_14058F9C0* pMember;

    JsonIterator_14058F9C0(const JsonMember_14058F9C0* p) : pMember(p) {}
    const JsonMember_14058F9C0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_14058F9C0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_14058F9C0 JsonValue_140675930::MemberEnd() const { return JsonIterator_14058F9C0(reinterpret_cast<const JsonMember_14058F9C0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_14058F9C0 FindMember(const char* pName) const { return JsonIterator_14058F9C0(value.FindMember(pName).pMember); }
    JsonIterator_14058F9C0 MemberEnd() const { return value.MemberEnd(); }
};
static __forceinline JsonIterator_14058F9C0 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_14058F9C0(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_14058F9C0 End(const JsonObject_140675930& t) { return JsonIterator_14058F9C0(t.value.Members() + t.value.nSize); }
static __forceinline JsonIterator_14058F9C0 End2(const JsonObject_140675930 t) { return t.MemberEnd(); }


struct Component_140594670_;
struct Registry_140594670;
struct Reader_14067F590 { void* p; };
struct Value_14067F590 { const JsonValue_140675930* pValue; };
__declspec(noalias) Component_140594670_& sub_0000000140594670(Registry_140594670& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140594670

struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40
// Where the id is, and if it is new.
struct InsertResult_140138740
{
    void* pNode;                            // 0x00
    void* pBucket;                          // 0x08
    void* pEnd;                             // 0x10
    bool bInserted;                         // 0x18
};
struct IntHashSet_140138740 : BlzIntHashTable
{
    InsertResult_140138740 Emplace(const int& key);   // 0x0000000140138740

    __forceinline void Reserve(unsigned int n) { sub_0000000140086A40_Rehash(this, static_cast<unsigned long long>(static_cast<float>(n) / fMaxLoadFactor + 0.5f)); }
};
struct Component_14058F9C0
{
    char a00[0xB8];                         // 0x00
    IntHashSet_140138740 tMissiles;         // 0xB8
};

static __forceinline Component_14058F9C0& Add(Registry_140594670& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, JsonObject_140675930 tObject)
{
    return reinterpret_cast<Component_14058F9C0&>(sub_0000000140594670(tRegistry, nEntity, tReader, reinterpret_cast<const Value_14067F590&>(tObject)));
}
// 0x000000014058F9C0
void sub_000000014058F9C0(Registry_140594670& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const JsonObject_140675930& tObject)
{
    Component_14058F9C0& tComponent = reinterpret_cast<Component_14058F9C0&>(sub_0000000140594670(tRegistry, nEntity, tReader, reinterpret_cast<const Value_14067F590&>(static_cast<const JsonObject_140675930&>(JsonObject_140675930(tObject)))));
    const JsonIterator_14058F9C0 itReplace = Find(tObject, "missilesToReplace");
    if (itReplace != End(tObject))
    {
        const JsonObject_140675930 tList(itReplace->value);
        const JsonIterator_14058F9C0 it = Find(tList, "missiles");
        if (it != tList.MemberEnd())
        {
            tComponent.tMissiles.Reserve(it->value.nSize);
            for (const JsonValue_140675930& tId : it->value)
                tComponent.tMissiles.Emplace(tId.nSize);
        }
    }
}
