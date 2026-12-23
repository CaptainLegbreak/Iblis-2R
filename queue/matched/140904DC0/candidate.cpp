// Reads how one foot is set up for the walk from its JSON object: the bones' names, how far the knee may stretch, and
// the tracks that switch it.
// A string with a 16-character buffer of its own.
struct String_140904DC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[64];                       // 0x18
};
// The name of a track as the hash of its text and the pieces it is built from.
struct Track_140904DC0
{
    unsigned int nHash;                     // 0x0
    unsigned int aParts[3];                 // 0x4
};
struct Item_140907EC0
{
    String_140904DC0 tFootBone;             // 0x000
    String_140904DC0 tKneeBone;             // 0x058
    String_140904DC0 tHipBone;              // 0x0B0
    Track_140904DC0 tLocationTrack;         // 0x108
    unsigned int nEnabledTrack;             // 0x118
    float fHyperExtensionStart;             // 0x11C
    float fHyperExtensionScale;             // 0x120
    bool bDefaultEnabled;                   // 0x124
    unsigned char nKneeRotationAxis;        // 0x125
    bool bFlipKneeRotationAxis;             // 0x126
};
static_assert(sizeof(Item_140907EC0) == 0x128, "");

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140904DC0;
struct JsonIterator_140904DC0;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140904DC0 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    double GetDouble() const;   // 0x00000001400DC530
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140904DC0 MemberEnd() const;
    float GetFloat() const { return static_cast<float>(GetDouble()); }
    int GetInt() const { return static_cast<int>(nSize); }
    bool GetBool() const { return reinterpret_cast<const unsigned short*>(this)[7] == 10; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
};
struct JsonMember_140904DC0
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_140904DC0
{
    const JsonMember_140904DC0* pMember;

    JsonIterator_140904DC0(const JsonMember_140904DC0* p) : pMember(p) {}
    const JsonMember_140904DC0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140904DC0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140904DC0 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_140904DC0(reinterpret_cast<const JsonMember_140904DC0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_140904DC0 FindMember(const char* pName) const { return JsonIterator_140904DC0(value.FindMember(pName).pMember); }
    JsonIterator_140904DC0 MemberEnd() const { return value.MemberEnd(); }
};
struct Name_140907E00
{
    const void* pName;
    Name_140907E00(const void* pNameIn) : pName(pNameIn) {}
};
struct Document_140907E00;
struct String_140088E90;
bool sub_0000000140907E00(Document_140907E00* pDocument, Name_140907E00 tName, String_140088E90* pOut);   // 0x0000000140907E00
struct JsonObject;
bool sub_0000000140603470(JsonObject** ppObject, const void* pName, unsigned int* pHash);   // 0x0000000140603470
Track_140904DC0* sub_0000000140968E80(Track_140904DC0* pOut, const char* szName);   // 0x0000000140968E80

// 0x0000000140904DC0
void sub_0000000140904DC0(Item_140907EC0* pEntry, const JsonObject_1406E5560& tObject)
{
    sub_0000000140907E00((Document_140907E00*)&tObject, "footBoneName", (String_140088E90*)&pEntry->tFootBone);
    sub_0000000140907E00((Document_140907E00*)&tObject, "kneeBoneName", (String_140088E90*)&pEntry->tKneeBone);
    sub_0000000140907E00((Document_140907E00*)&tObject, "hipBoneName", (String_140088E90*)&pEntry->tHipBone);
    const JsonIterator_140904DC0 itStart = tObject.FindMember("hyperExtensionStart");
    if (itStart != tObject.MemberEnd())
        pEntry->fHyperExtensionStart = itStart->value.GetFloat();
    const JsonIterator_140904DC0 itScale = tObject.FindMember("hyperExtensionScale");
    if (itScale != tObject.value.MemberEnd())
        pEntry->fHyperExtensionScale = itScale->value.GetFloat();
    const JsonIterator_140904DC0 itEnabled = tObject.FindMember("defaultEnabled");
    if (itEnabled != tObject.value.MemberEnd())
        pEntry->bDefaultEnabled = itEnabled->value.GetBool();
    sub_0000000140603470((JsonObject**)&tObject, "enabledTrackName", &pEntry->nEnabledTrack);
    const JsonIterator_140904DC0 itAxis = tObject.FindMember("kneeRotationAxis");
    if (itAxis != tObject.value.MemberEnd())
        pEntry->nKneeRotationAxis = static_cast<unsigned char>(itAxis->value.GetInt());
    const JsonIterator_140904DC0 itFlip = tObject.FindMember("flipKneeRotationAxis");
    if (itFlip != tObject.MemberEnd())
        pEntry->bFlipKneeRotationAxis = itFlip->value.GetBool();
    const char* szTrack = "";
    const JsonIterator_140904DC0 itTrack = tObject.FindMember("locationTrackName");
    if (itTrack != tObject.value.MemberEnd())
        szTrack = itTrack->value.GetString();
    Track_140904DC0 tTrack;
    pEntry->tLocationTrack = *sub_0000000140968E80(&tTrack, szTrack);
}
