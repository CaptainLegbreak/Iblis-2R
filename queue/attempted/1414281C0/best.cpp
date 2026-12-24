// The padding scheme's name: "EMSA1(" + the hash's name + ")".
void sub_0000000140752EC0(void*, unsigned long long);   // 0x0000000140752EC0

struct String_1414281C0
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    String_1414281C0(String_1414281C0&& o) : nSize(0), nRes(0)
    {
        for (int i = 0; i < 16; ++i)
            aBuf[i] = o.aBuf[i];
        nSize = o.nSize;
        nRes = o.nRes;
        o.nSize = 0;
        o.nRes = 15;
        o.aBuf[0] = 0;
    }
    ~String_1414281C0()
    {
        if (nRes >= 16)
            sub_0000000140752EC0(pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
};

String_1414281C0* sub_00000001413B42F0(String_1414281C0* pString, float fOffsetUnused, const char* pText, unsigned long long nCount);   // 0x00000001413B42F0
// iblis: differs the library's insert at offset 0: link-time code generation dropped the offset argument, so it is a float here to leave rdx unset
struct String_140B47040;
String_1414281C0* sub_0000000140B47040(String_1414281C0* pString, const char* pText, unsigned long long nCount);   // 0x0000000140B47040
extern const char g_00000001416321B4[];   // 0x00000001416321B4

struct HashFunction_1414281C0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual String_1414281C0 Name() const;   // +0x38
};

struct Emsa1_1414281C0
{
    void* pVtbl;
    HashFunction_1414281C0* pHash;          // 0x08

    String_1414281C0 Name() const;
};

// 0x00000001414281C0
String_1414281C0 Emsa1_1414281C0::Name() const
{
    float fOffset;
    String_1414281C0 tHash = pHash->Name();
    String_1414281C0 tLeft(static_cast<String_1414281C0&&>(*sub_00000001413B42F0(&tHash, fOffset, "EMSA1(", 6)));
    return static_cast<String_1414281C0&&>(*sub_0000000140B47040(&tLeft, g_00000001416321B4, 1));
}
