// Source by chat 2r-fla4 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Text_141313CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    Text_141313CF0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength); }
    Text_141313CF0(Text_141313CF0&& tOther)
    {
        if ((tOther.nCapacity & 0x8000000000000000ull) == 0)
        {
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity & 0x7FFFFFFFFFFFFFFFull;
            tOther.nSize = 0;
            tOther.nCapacity = 0x800000000000000Full;
            tOther.pData = tOther.aBuffer;
            tOther.aBuffer[0] = 0;
        }
        else
            sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), tOther.pData, tOther.nSize);
    }
    ~Text_141313CF0()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    Text_141313CF0& operator=(Text_141313CF0&& tOther)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tOther));
        return *this;
    }
};

// Returns the text, falling back to the default text when it is empty.
// 0x0000000141313CF0
Text_141313CF0 sub_0000000141313CF0()
{
    Text_141313CF0 tText(g_00000001415F6C40, 0);
    if (tText.nSize)
        return static_cast<Text_141313CF0&&>(tText);
    tText = Text_141313CF0(g_00000001415F6C40, 0);
    // non-original: both returns are the same; the repeated check gives the original's two copies of the return
    if (tText.nSize)
        return static_cast<Text_141313CF0&&>(tText);
    return static_cast<Text_141313CF0&&>(tText);
}
