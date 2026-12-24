// Resolves a result on first use and returns a copy of its text: a kind-0 result looks its id up once (state 3 when
// a name was found and stored, 2 when not), a kind-1 result is resolved by 0x14008D4B0; resolved results are left as
// they are. The copy is empty when the result has no text.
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

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_14008DCB0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    __forceinline String_14008DCB0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
    __forceinline String_14008DCB0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~String_14008DCB0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The looked-up name: the same string layout, its inline buffer held as two qwords, which keeps it below the
// found text in the frame (the /GS layout puts char buffers next to the cookie).
struct Name_14008D360
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aStorage[2];             // 0x18

    __forceinline Name_14008D360()
    {
        pData = reinterpret_cast<char*>(aStorage);
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
    ~Name_14008D360()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// The found name as an optional text (the layout 0x14008D2C0 names Text_14008DF30).
struct Found_14008D360
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[16];                           // 0x18
    bool bOwned;                                // 0x28

    ~Found_14008D360()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Text_14008DF30
{
    union
    {
        String_14008DCB0 tValue;                // 0x00
    };
    bool bOwned;                             // 0x28
    Text_14008DF30() {}
    ~Text_14008DF30()
    {
        if (bOwned)
            tValue.~String_14008DCB0();
    }
};
struct Result_14008DF30;
void sub_000000014008DCB0(Text_14008DF30* pText, Result_14008DF30* pOut);   // 0x000000014008DCB0

struct Text_140C45CE0;
bool sub_0000000140C02AF0(unsigned long long nId, Text_140C45CE0* pName);   // 0x0000000140C02AF0
// iblis: differs the id is passed here as the full 64-bit value the result holds

struct Value_14008D2C0
{
    int nKind;                              // 0x00
    void* pValue;                           // 0x08
};

struct Result_14008D2C0
{
    int nState;                             // 0x00
    Value_14008D2C0 tValue;                 // 0x08
    Text_14008DF30 tText;                   // 0x18
    void* pShared;                          // 0x48

    Text_14008DF30* GetText(Text_14008DF30* pOut);
};
void sub_000000014008D4B0(Result_14008D2C0* pResult);   // 0x000000014008D4B0

// 0x000000014008D360
Text_14008DF30* Result_14008D2C0::GetText(Text_14008DF30* pOut)
{
    if ((unsigned int)nState <= 1)
    {
        switch (tValue.nKind)
        {
        case 0:
        {
            Name_14008D360 tName;
            int nNewState;
            if (sub_0000000140C02AF0((unsigned long long)tValue.pValue, reinterpret_cast<Text_140C45CE0*>(&tName)))
            {
                {
                    Found_14008D360 tFound;
                    tFound.bOwned = true;
                    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tFound), tName.pData, tName.nSize);
                    sub_000000014008DCB0(reinterpret_cast<Text_14008DF30*>(&tFound), reinterpret_cast<Result_14008DF30*>(&tText));
                }
                nNewState = 3;
            }
            else
            {
                nNewState = 2;
            }
            nState = nNewState;
            break;
        }
        case 1:
            sub_000000014008D4B0(this);
            break;
        }
    }
    const bool bOwned = tText.bOwned;
    pOut->bOwned = bOwned;
    if (bOwned)
        new (&pOut->tValue) String_14008DCB0(tText.tValue.pData, tText.tValue.nSize);
    return pOut;
}
