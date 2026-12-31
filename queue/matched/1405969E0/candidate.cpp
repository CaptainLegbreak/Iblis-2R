// Reads the effects an attack shows from its JSON object: the bones they start at, what replaces them and which are off.
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1405969E0;
struct JsonIterator_1405969E0;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1405969E0 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1405969E0 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsTrue() const { return reinterpret_cast<const unsigned short*>(this)[7] == 10; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    bool IsString() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 10) & 1; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonMember_1405969E0* Members() const { return reinterpret_cast<const JsonMember_1405969E0*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* end() const { return begin() + nSize; }
};
struct JsonMember_1405969E0
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_1405969E0
{
    const JsonMember_1405969E0* pMember;

    JsonIterator_1405969E0(const JsonMember_1405969E0* p) : pMember(p) {}
    const JsonMember_1405969E0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1405969E0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1405969E0 JsonValue_140675930::MemberEnd() const { return JsonIterator_1405969E0(reinterpret_cast<const JsonMember_1405969E0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_1405969E0 FindMember(const char* pName) const { return JsonIterator_1405969E0(value.FindMember(pName).pMember); }
    JsonIterator_1405969E0 MemberEnd() const { return value.MemberEnd(); }
};
static __forceinline JsonIterator_1405969E0 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_1405969E0(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_1405969E0 End(const JsonObject_140675930& t) { return JsonIterator_1405969E0(t.value.Members() + t.value.nSize); }
static __forceinline JsonIterator_1405969E0 End2(const JsonObject_140675930 t) { return t.MemberEnd(); }


typedef JsonValue_140675930 JsonValue_237550;
struct Array_0000000140492A60;
struct BackInserter_14059C390 { Array_0000000140492A60* pArray; };
BackInserter_14059C390* sub_000000014059C390(BackInserter_14059C390* pResult, const JsonValue_140675930* pFirst, const JsonValue_140675930* pLast, Array_0000000140492A60* pArray, int nUnused);   // 0x000000014059C390
// iblis: differs the entries, the array and the empty callable (written as 0) are under the types this unit names
void sub_000000014059C100(Array_0000000140492A60* pArray);   // 0x000000014059C100
struct Overrides_1405969E0
{
    void* a000[0x24];
};
struct VfxRules;
struct ValueRef
{
    const JsonValue_140675930* pValue;
};
void sub_0000000140596CD0(VfxRules* pRules, ValueRef* pObject);   // 0x0000000140596CD0
static __forceinline void ReadOverrides(Overrides_1405969E0& tOverrides, ValueRef tObject) { sub_0000000140596CD0(reinterpret_cast<VfxRules*>(&tOverrides), &tObject); }
struct Entry_1405969E0
{
    Overrides_1405969E0 tOverrides;         // 0x000
    bool bDisabled;                         // 0x120
};
struct Component_1405969E0
{
    char aBones[0x18];                      // 0x000
    Entry_1405969E0 tAttempt;               // 0x018
    Entry_1405969E0 tSuccess;               // 0x140
    Entry_1405969E0 tFail;                  // 0x268
};
struct Record_140596C30;
struct Table_140596C30;
struct Registry_140536F80
{
    Table_140596C30& Assure();   // 0x0000000140536F80
    // iblis: differs the pool is under the name the next call knows it by
};
Record_140596C30* sub_0000000140596C30(Table_140596C30* pTable, void* pArg, unsigned int nId);   // 0x0000000140596C30

// 0x00000001405969E0
void sub_00000001405969E0(Registry_140536F80& tRegistry, unsigned int nEntity, void* pType, const JsonObject_140675930& tObject)
{
    Table_140596C30& tPool = tRegistry.Assure();
    Component_1405969E0& tComponent = *reinterpret_cast<Component_1405969E0*>(sub_0000000140596C30(&tPool, &tRegistry, nEntity));
    const JsonIterator_1405969E0 itBones = Find(tObject, "vfxSpawnBones");
    if (itBones != tObject.MemberEnd())
    {
        BackInserter_14059C390 tOut;
        const JsonValue_140675930* const pFirst = itBones->value.begin(); const JsonValue_140675930* const pLast = pFirst + itBones->value.nSize; sub_000000014059C390(&tOut, pFirst, pLast, reinterpret_cast<Array_0000000140492A60*>(tComponent.aBones), 0);
    }
    else
        sub_000000014059C100(reinterpret_cast<Array_0000000140492A60*>(tComponent.aBones));
    {
        const JsonIterator_1405969E0 it = Find(tObject, "attackAttemptVfxOverrides");
        if (it != tObject.MemberEnd())
            ReadOverrides(tComponent.tAttempt.tOverrides, ValueRef{ &it->value });
    }
    {
        const JsonIterator_1405969E0 it = Find(tObject, "attackSuccessVfxOverrides");
        if (it != tObject.MemberEnd())
            ReadOverrides(tComponent.tSuccess.tOverrides, ValueRef{ &it->value });
    }
    {
        const JsonIterator_1405969E0 it = Find(tObject, "attackFailVfxOverrides");
        if (it != tObject.MemberEnd())
            ReadOverrides(tComponent.tFail.tOverrides, ValueRef{ &it->value });
    }
    {
        const JsonIterator_1405969E0 it = Find(tObject, "disableAttemptVfx");
        if (it != tObject.MemberEnd())
            tComponent.tAttempt.bDisabled = it->value.IsTrue();
    }
    {
        const JsonIterator_1405969E0 it = Find(tObject, "disableSuccessVfx");
        if (it != tObject.MemberEnd())
            tComponent.tSuccess.bDisabled = it->value.IsTrue();
    }
    {
        const JsonIterator_1405969E0 it = Find(tObject, "disableFailVfx");
        if (it != tObject.MemberEnd())
            tComponent.tFail.bDisabled = it->value.IsTrue();
    }
}
