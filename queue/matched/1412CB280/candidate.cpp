// 0x00000001412CB280  read a text value from a source into this object's name; when it is missing, reset to the
// defaults (kind 8, size 400) with an empty value
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView;
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct StringView
{
    StringView& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    StringView()
    {
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = 15;
        bLocal = 1;
    }
    explicit StringView(const char* szText)
    {
        sub_000000014005CDA0((String_140035890*)this, szText, 0);
    }
    ~StringView()
    {
        if (!bLocal)
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

struct Source_1412C8000;
bool sub_00000001412C8000(Source_1412C8000* pSource, StringView* pValue); // 0x00000001412C8000

struct Connection_1412CB430
{
    char pad00[0x78];
    char tName[0x50];               // 0x78
    int nSize;                      // 0xC8
    char padCC[0xF8 - 0xCC];
    int nKind;                      // 0xF8

    void sub_00000001412CB280(Source_1412C8000* pSource);
};
void sub_00000001412CB430(Connection_1412CB430* pThis, const StringView& tStatus);   // 0x00000001412CB430

// 0x00000001412CB280
void Connection_1412CB430::sub_00000001412CB280(Source_1412C8000* pSource)
{
    StringView tValue;
    if (!sub_00000001412C8000(pSource, &tValue))
    {
        nKind = 8;
        nSize = 400;
        sub_00000001412CB430(this, StringView(""));
    }
    else
        ((StringView*)tName)->assign(tValue.pData, tValue.nSize);
}
