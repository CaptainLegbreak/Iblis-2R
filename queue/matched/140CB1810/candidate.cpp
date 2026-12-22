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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

__forceinline unsigned long long Length_140CB1810(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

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

// A string with a 512-character local buffer.
struct LongString_140CB1810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[0x200];                    // 0x18

    LongString_140CB1810(const char* sz)
    {
        pData = aBuffer;
        nCapacity = 0x80000000000001FFull;
        nSize = 0;
        aBuffer[0] = 0;
        sub_0000000140069E00(this, sz, Length_140CB1810(sz));
    }
    ~LongString_140CB1810()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

// The game that is waiting to be created, when there is one.
struct Pending_1404D3480
{
    char aValue[0x120];                     // 0x000  starts with the game name
    bool bEngaged;                          // 0x120
};

struct Registry_140C062C0
{
    char pad000000[0x5162F0];
    Pending_1404D3480 tPending;             // 0x5162F0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

bool sub_00000001404DD2F0(const char* szName);   // 0x00000001404DD2F0

struct Panel_140CB1810
{
    char pad000[0x210];
    String_140088E90 tName;                 // 0x210
};

// 0x0000000140CB1810
void sub_0000000140CB1810(Panel_140CB1810* pPanel)
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    if (pRegistry->tPending.bEngaged)
    {
        LongString_140CB1810 tName(*(const char**)pRegistry->tPending.aValue);
        pPanel->tName.MoveFrom(*(String_140088E90*)&tName);
    }
    if (pPanel->tName.nSize != 0 && !sub_00000001404DD2F0(pPanel->tName.pData))
    {
        StringView_1401EB9D0 tKey("CensorGameNameAndPassword", 0x19);
        const char* szText = (const char*)sub_00000001404C3C50(&tKey);
        sub_0000000140069E00(&pPanel->tName, szText, Length_140CB1810(szText));
    }
}
