
// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
String_140035890* sub_0000000140088E90(String_140035890* pDst, const String_140035890* pSrc);   // 0x0000000140088E90

struct Object_0000000140C60E10;
void sub_000000014119D330(Object_0000000140C60E10* pThis, const Object_0000000140C60E10* pOther);   // 0x000000014119D330

struct Object_0000000140C60E10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    Object_0000000140C60E10(const Object_0000000140C60E10& other);

    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    unsigned int n28;                       // 0x28
    String_140035890 tName;                 // 0x30
};

// Copy-constructs the object: an empty head and name, then the head copied (when it is another object), the value
// at 0x28 and the name.
// 0x0000000140C60E10
Object_0000000140C60E10::Object_0000000140C60E10(const Object_0000000140C60E10& other)
{
    n08 = 0;
    n10 = 0;
    n18 = 0;
    n20 = 0;
    tName.nSize = 0;
    tName.nCapacity = 0xF;
    tName.bNotOwned = 1;
    tName.pData = tName.aBuffer;
    tName.pData[0] = '\0';
    if (&other != this)
    {
        Clear();
        sub_000000014119D330(this, &other);
    }
    n28 = other.n28;
    sub_0000000140088E90(&tName, &other.tName);
}
