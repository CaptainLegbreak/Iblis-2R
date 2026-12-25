struct JsonMember;

// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { unsigned int nUint; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    bool IsUint() const { return (nFlags >> 6) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                       // 0x10
};
struct JsonObject
{
    unsigned int nSize;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
// iblis: differs the iterator it returns is one pointer in memory, written here as the pointer to that memory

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

__forceinline It Find(JsonObject* const& pObject, const char* szName)
{
    It tOut;
    return It(*(It*)FindMember(pObject, &tOut.p, szName));
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

struct Layers_14058E730
{
    unsigned int nHide;                     // 0x00
    unsigned int nShow;                     // 0x04
};
static __forceinline void ReadUint(JsonObject* const& pObject, const char* szName, unsigned int& nValue)
{
    It tMember = Find(pObject, szName);
    if (tMember == MemberEnd(pObject))
        return;
    nValue = tMember->value.nUint;
}
// The layers to fill in, handed over by value.
struct Ref
{
    Layers_14058E730* p;                    // 0x00

    Layers_14058E730* operator->() const { return p; }
};

// Reads the "layersToHide" and "layersToShow" masks from a JSON object, keeping the old value for any member that is
// missing or not an unsigned number.
// 0x000000014058E730
void sub_000000014058E730(Ref pLayers, JsonObject** ppObject)
{
    ReadUint(*ppObject, "layersToHide", pLayers->nHide);
    ReadUint(*ppObject, "layersToShow", pLayers->nShow);
}
