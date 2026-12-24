// Fills the game-creation panel's name: takes the pending game's name when there is one, then, if the name is
// not empty and fails the name check, replaces it with the localized "CensorGameNameAndPassword" text.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

__forceinline unsigned long long Length_140C350B0(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A string with a 512-character local buffer.
struct LongString_140C350B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[0x200];                    // 0x18

    LongString_140C350B0(const char* sz)
    {
        pData = aBuffer;
        nCapacity = 0x80000000000001FFull;
        nSize = 0;
        aBuffer[0] = 0;
        sub_00000001400648B0(this, sz, Length_140C350B0(sz));
    }
    ~LongString_140C350B0()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

// The game that is waiting to be created, when there is one.
struct Pending_140486D80
{
    char aValue[0x120];                     // 0x000  starts with the game name
    bool bEngaged;                          // 0x120
};

struct Registry_140B8B7B0
{
    char pad000000[0x5162F0];
    Pending_140486D80 tPending;             // 0x5162F0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

bool sub_0000000140490B10(const char* szName);   // 0x0000000140490B10

struct Panel_140C350B0
{
    char pad000[0x210];
    String_14007A040 tName;                 // 0x210
};

// 0x0000000140C350B0
void sub_0000000140C350B0(Panel_140C350B0* pPanel)
{
    Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    if (pRegistry->tPending.bEngaged)
    {
        LongString_140C350B0 tName(*(const char**)pRegistry->tPending.aValue);
        pPanel->tName.MoveFrom(*(String_14007A040*)&tName);
    }
    if (pPanel->tName.nSize != 0 && !sub_0000000140490B10(pPanel->tName.pData))
    {
        StringView_1401A9400 tKey("CensorGameNameAndPassword", 0x19);
        const char* szText = (const char*)sub_0000000140477D70(&tKey);
        sub_00000001400648B0(&pPanel->tName, szText, Length_140C350B0(szText));
    }
}
