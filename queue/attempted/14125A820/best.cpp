// iblis: std:c++17
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
// Protobuf 2.6 generated Clear(): one optional message field, then the inlined UnknownFieldSet::Clear (LTCG).

// protobuf 2.6 (protobuf_blz) UnknownField, 16 bytes
struct UnknownField_000000014125A820
{
    unsigned int nNumber;
    unsigned int nType;
    unsigned long long nData;
};

struct UnknownFieldList_000000014125A820
{
    UnknownField_000000014125A820* pData;
    unsigned long long nSize;
};

void sub_0000000140A7D770(UnknownField_000000014125A820* pField);   // 0x0000000140A7D770

// protobuf's UnknownFieldSet: Clear() and ClearFallback() are inlined here (LTCG)
struct UnknownFieldSet_000000014125A820
{
    UnknownFieldList_000000014125A820* pFields;

    void ClearFallback()
    {
        for (int i = 0; i < pFields->nSize; i++)
        {
            sub_0000000140A7D770(&pFields->pData[i]);
        }
        pFields->nSize = 0;
    }

    void Clear()
    {
        if (pFields != nullptr)
        {
            ClearFallback();
        }
    }
};

struct SubMessage_000000014125A820;
void sub_0000000141203200(SubMessage_000000014125A820* pMessage);   // 0x0000000141203200

struct Message_000000014125A820
{
    void* pVtable;
    UnknownFieldSet_000000014125A820 tUnknownFields;
    unsigned int aHasBits[1];
    char pad14[4];
    SubMessage_000000014125A820* pField;   // 0x18

    void Clear();
    UnknownFieldSet_000000014125A820* mutable_unknown_fields() { return &tUnknownFields; }
};

// 0x000000014125A820
void Message_000000014125A820::Clear()
{
    if (aHasBits[0] & 0x1)
    {
        if (pField != nullptr)
            sub_0000000141203200(pField);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    mutable_unknown_fields()->Clear();
}
