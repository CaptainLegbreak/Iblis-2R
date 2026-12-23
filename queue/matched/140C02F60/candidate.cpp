// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Settings_140C2BBE0
{
    bool sub_0000000140C2BBE0(const String_140035890& tKey, void* pValue);   // 0x0000000140C2BBE0
};

struct Manager
{
    char _unk0x0[0x50BA20];
    Settings_140C2BBE0 tSettings;                    // 0x50BA20
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// 0x0000000140C02F60
bool sub_0000000140C02F60(void* pValue)
{
    return ((Manager*)sub_0000000140C062C0())->tSettings.sub_0000000140C2BBE0(String_140035890("motd", 4), pValue);
}
