// iblis: std:c++17
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// protobuf 2.6 (protobuf_blz) UnknownField, 16 bytes
struct UnknownField_00000001407228A0
{
    unsigned int nNumber;
    unsigned int nType;
    unsigned long long nData;
};

struct UnknownFieldList_00000001407228A0
{
    UnknownField_00000001407228A0* pData;
    unsigned long long nSize;
};

void sub_0000000140A7D770(UnknownField_00000001407228A0* pField);   // 0x0000000140A7D770

// protobuf's UnknownFieldSet: Clear() and ClearFallback() are inlined here (LTCG)
struct UnknownFieldSet_00000001407228A0
{
    UnknownFieldList_00000001407228A0* pFields;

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

struct Message_00000001407228A0
{
    void* pVtable;
    UnknownFieldSet_00000001407228A0 tUnknownFields;
    unsigned int aHasBits[1];
    char pad14[4];
    unsigned char aFields[0x19];

    void Clear();
    UnknownFieldSet_00000001407228A0* mutable_unknown_fields() { return &tUnknownFields; }
};

// 0x00000001407228A0
void Message_00000001407228A0::Clear()
{
    if (aHasBits[0] & 0x3F)
    {
        memset(aFields, 0, sizeof(aFields));
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    mutable_unknown_fields()->Clear();
}
