extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the tree's name comes from one unit's member operator= (0x140C46120); 256 units call it as this plain string assign
int sub_0000000140BC5FB0(void* pFirst, void* pSecond);   // 0x0000000140BC5FB0

// A protobuf string: its text and length.
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern const char g_00000001417D3290[];   // 0x00000001417D3290

// bgs Variant: a oneof whose case 4 is the string value.
struct Variant_140C5DB00
{
    char aUnknown[0x18];
    ProtoString_1413B9650* pString;         // 0x18
    int nValueCase;                         // 0x20

    bool has_string_value() const { return nValueCase == 4; }
    const ProtoString_1413B9650& string_value() const { return has_string_value() ? *pString : *g_0000000141DEAF58; }
};

struct Default_1411ACBE0
{
    char aUnknown[0x20];
    Variant_140C5DB00* pField2;
};
extern Default_1411ACBE0* g_0000000141E0FB88;   // 0x0000000141E0FB88

struct Message;
void sub_00000001411C7CC0(Message* pThis);   // 0x00000001411C7CC0

// bgs Attribute: a name and a variant value.
struct Message_00000001411C8380
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    Variant_140C5DB00* pValue;              // 0x20

    Message_00000001411C8380()
        : pVtbl(g_00000001417D3290), pUnknownFields(nullptr)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
        pValue = nullptr;
    }
    ~Message_00000001411C8380() { sub_00000001411C7CC0((Message*)this); }
    void MergeFrom(const Message_00000001411C8380& from);

    bool has_name() const { return (aHasBits[0] & 1u) != 0; }
    bool has_value() const { return (aHasBits[0] & 2u) != 0; }
    const ProtoString_1413B9650& name() const { return *pName; }
    const Variant_140C5DB00& value() const { return pValue ? *pValue : *g_0000000141E0FB88->pField2; }
};

struct AttributeList_140C5DB00
{
    Message_00000001411C8380** ppElements;
    int nSize;
};

// Looks up the attribute with the given name and copies its string value out.
// 0x0000000140C5DB00
bool sub_0000000140C5DB00(const AttributeList_140C5DB00* pList, void* pName, void* pOut)
{
    for (Message_00000001411C8380** pp = pList->ppElements, **ppEnd = pList->ppElements + pList->nSize; pp != ppEnd; ++pp)
    {
        Message_00000001411C8380 tAttribute;
        tAttribute.MergeFrom(**pp);
        if (tAttribute.has_name() && tAttribute.has_value() && tAttribute.value().has_string_value()
            && !sub_0000000140BC5FB0(tAttribute.name().pData, pName))
        {
            const ProtoString_1413B9650& tValue = tAttribute.value().string_value();
            sub_0000000140069E00(pOut, tValue.pData, tValue.nSize);
            return true;
        }
    }
    return false;
}
