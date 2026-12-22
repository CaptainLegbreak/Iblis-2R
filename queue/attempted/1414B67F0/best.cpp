// The padding scheme's name: "EMSA1(" + the hash's name + ")".
void sub_00000001407C3A90(void*, unsigned long long);   // 0x00000001407C3A90

struct String_1414B67F0
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    String_1414B67F0(String_1414B67F0&& o) : nSize(0), nRes(0)
    {
        for (int i = 0; i < 16; ++i)
            aBuf[i] = o.aBuf[i];
        nSize = o.nSize;
        nRes = o.nRes;
        o.nSize = 0;
        o.nRes = 15;
        o.aBuf[0] = 0;
    }
    ~String_1414B67F0()
    {
        if (nRes >= 16)
            sub_00000001407C3A90(pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
};

String_1414B67F0* sub_0000000141442930(String_1414B67F0* pString, float fOffsetUnused, const char* pText, unsigned long long nCount);   // 0x0000000141442930
// iblis: differs the library's insert at offset 0: link-time code generation dropped the offset argument, so it is a float here to leave rdx unset
struct String_140BC1380;
String_1414B67F0* sub_0000000140BC1380(String_1414B67F0* pString, const char* pText, unsigned long long nCount);   // 0x0000000140BC1380
extern const char g_000000014171E338[];   // 0x000000014171E338

struct HashFunction_1414B67F0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual String_1414B67F0 Name() const;   // +0x38
};

struct Emsa1_1414B67F0
{
    void* pVtbl;
    HashFunction_1414B67F0* pHash;          // 0x08

    String_1414B67F0 Name() const;
};

// 0x00000001414B67F0
String_1414B67F0 Emsa1_1414B67F0::Name() const
{
    float fOffset;
    String_1414B67F0 tHash = pHash->Name();
    String_1414B67F0 tLeft(static_cast<String_1414B67F0&&>(*sub_0000000141442930(&tHash, fOffset, "EMSA1(", 6)));
    return static_cast<String_1414B67F0&&>(*sub_0000000140BC1380(&tLeft, g_000000014171E338, 1));
}
