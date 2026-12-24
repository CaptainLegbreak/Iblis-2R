// Reads how one foot is set up for the walk from its JSON object: the bones' names, how far the knee may stretch, and
// the tracks that switch it.
// A string with a 16-character buffer of its own.
struct String_140893820
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[64];                       // 0x18
};
// The name of a track as the hash of its text and the pieces it is built from.
struct Track_140893820
{
    unsigned int nHash;                     // 0x0
    unsigned int aParts[3];                 // 0x4
};
struct Item_1408968A0
{
    String_140893820 tFootBone;             // 0x000
    String_140893820 tKneeBone;             // 0x058
    String_140893820 tHipBone;              // 0x0B0
    Track_140893820 tLocationTrack;         // 0x108
    unsigned int nEnabledTrack;             // 0x118
    float fHyperExtensionStart;             // 0x11C
    float fHyperExtensionScale;             // 0x120
    bool bDefaultEnabled;                   // 0x124
    unsigned char nKneeRotationAxis;        // 0x125
    bool bFlipKneeRotationAxis;             // 0x126
};
static_assert(sizeof(Item_1408968A0) == 0x128, "");

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140893820;
struct JsonIterator_140893820;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140893820 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    double GetDouble() const;   // 0x00000001400C4D20
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140893820 MemberEnd() const;
    float GetFloat() const { return static_cast<float>(GetDouble()); }
    int GetInt() const { return static_cast<int>(nSize); }
    bool GetBool() const { return reinterpret_cast<const unsigned short*>(this)[7] == 10; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
};
struct JsonMember_140893820
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140893820
{
    const JsonMember_140893820* pMember;

    JsonIterator_140893820(const JsonMember_140893820* p) : pMember(p) {}
    const JsonMember_140893820* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140893820 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140893820 JsonValue_140675930::MemberEnd() const { return JsonIterator_140893820(reinterpret_cast<const JsonMember_140893820*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140893820 FindMember(const char* pName) const { return JsonIterator_140893820(value.FindMember(pName).pMember); }
    JsonIterator_140893820 MemberEnd() const { return value.MemberEnd(); }
};
struct Name_1408967E0
{
    const void* pName;
    Name_1408967E0(const void* pNameIn) : pName(pNameIn) {}
};
struct Document_1408967E0;
struct String_14007A040;
bool sub_00000001408967E0(Document_1408967E0* pDocument, Name_1408967E0 tName, String_14007A040* pOut);   // 0x00000001408967E0
struct JsonObject;
bool sub_00000001405945A0(JsonObject** ppObject, const void* pName, unsigned int* pHash);   // 0x00000001405945A0
Track_140893820* sub_00000001408F61B0(Track_140893820* pOut, const char* szName);   // 0x00000001408F61B0

// 0x0000000140893820
void sub_0000000140893820(Item_1408968A0* pEntry, const JsonObject_140675930& tObject)
{
    sub_00000001408967E0((Document_1408967E0*)&tObject, "footBoneName", (String_14007A040*)&pEntry->tFootBone);
    sub_00000001408967E0((Document_1408967E0*)&tObject, "kneeBoneName", (String_14007A040*)&pEntry->tKneeBone);
    sub_00000001408967E0((Document_1408967E0*)&tObject, "hipBoneName", (String_14007A040*)&pEntry->tHipBone);
    const JsonIterator_140893820 itStart = tObject.FindMember("hyperExtensionStart");
    if (itStart != tObject.MemberEnd())
        pEntry->fHyperExtensionStart = itStart->value.GetFloat();
    const JsonIterator_140893820 itScale = tObject.FindMember("hyperExtensionScale");
    if (itScale != tObject.value.MemberEnd())
        pEntry->fHyperExtensionScale = itScale->value.GetFloat();
    const JsonIterator_140893820 itEnabled = tObject.FindMember("defaultEnabled");
    if (itEnabled != tObject.value.MemberEnd())
        pEntry->bDefaultEnabled = itEnabled->value.GetBool();
    sub_00000001405945A0((JsonObject**)&tObject, "enabledTrackName", &pEntry->nEnabledTrack);
    const JsonIterator_140893820 itAxis = tObject.FindMember("kneeRotationAxis");
    if (itAxis != tObject.value.MemberEnd())
        pEntry->nKneeRotationAxis = static_cast<unsigned char>(itAxis->value.GetInt());
    const JsonIterator_140893820 itFlip = tObject.FindMember("flipKneeRotationAxis");
    if (itFlip != tObject.MemberEnd())
        pEntry->bFlipKneeRotationAxis = itFlip->value.GetBool();
    const char* szTrack = "";
    const JsonIterator_140893820 itTrack = tObject.FindMember("locationTrackName");
    if (itTrack != tObject.value.MemberEnd())
        szTrack = itTrack->value.GetString();
    Track_140893820 tTrack;
    pEntry->tLocationTrack = *sub_00000001408F61B0(&tTrack, szTrack);
}
