struct String_140CBFA50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_140CBFA50() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();   // 0x000000014005EF60
};

struct Object_140CBFA50
{
    String_140CBFA50 tName;                 // 0x000
    InlineString16 aStrings[8];             // 0x028
    char aUnk168[0x184 - 0x168];
    int n184;                               // 0x184
    void* p188;                             // 0x188

    Object_140CBFA50();
};

// Constructs the object: an empty name, eight empty strings, and the two fields after them cleared.
// 0x0000000140CBFA50
Object_140CBFA50::Object_140CBFA50()
{
    n184 = 0;
    p188 = 0;
}
