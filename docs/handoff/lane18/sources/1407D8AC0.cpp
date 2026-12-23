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
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nLength);   // 0x0000000140069E00
int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);   // 0x0000000140BC5FB0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_1407D8AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1407D8AC0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~String_1407D8AC0()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    String_1407D8AC0& operator=(const String_1407D8AC0& tOther)
    {
        sub_0000000140069E00((String_140035890*)this, tOther.pData, { tOther.nSize });
        return *this;
    }
};
struct Alias_1407D8AC0
{
    String_1407D8AC0 tName;                 // 0x00
    char unk0x28[0x10];
};
struct Command_1407D8AC0
{
    char unk0x00[0xB0];
    const char* szName;                     // 0xB0
    char unk0xB8[0xE8 - 0xB8];
    Alias_1407D8AC0* pAliases;              // 0xE8
    unsigned long long nAliases;            // 0xF0
};
struct Commands_1407D8AC0
{
    Command_1407D8AC0** ppCommands;         // 0x00
    unsigned long long nCommands;           // 0x08

    bool GetAlias(unsigned long long nCommand, unsigned long long nAlias, String_1407D8AC0& tAlias) const
    {
        const Command_1407D8AC0* pCommand = ppCommands[nCommand];
        if (nAlias >= pCommand->nAliases)
            return false;
        tAlias = pCommand->pAliases[nAlias].tName;
        return true;
    }
};

inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }
inline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }
// Says whether two texts are equal but for the case of the letters A to Z.
inline bool EqualNoCase(const char* sz1, const char* sz2)
{
    unsigned char n1, n2;
    do
    {
        n1 = Lower(*sz1++);
        n2 = Lower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 == n2;
}

// Finds a command by its name or one of its other names.
// 0x00000001407D8AC0
Command_1407D8AC0* sub_00000001407D8AC0(const Commands_1407D8AC0* pThis, const char* szName)
{
    if (!szName)
        return nullptr;
    for (unsigned long long i = 0; i < pThis->nCommands; ++i)
    {
        const Command_1407D8AC0* pCommand = pThis->ppCommands[i];
        if (pCommand)
        {
            bool bFound = sub_0000000140BC5FB0(szName, pCommand->szName) == 0;
            const unsigned long long nAliases = pCommand->nAliases;
            unsigned long long nAlias = 0;
            String_1407D8AC0 tAlias("", 0);
            while (!bFound && nAlias < nAliases)
            {
                const unsigned long long nThis = nAlias++;
                if (nThis >= pThis->ppCommands[i]->nAliases)
                    break;
                tAlias = pThis->ppCommands[i]->pAliases[nThis].tName;
                bFound = EqualNoCase(szName, tAlias.pData);
            }
            if (bFound)
                return pThis->ppCommands[i];
        }
    }
    return nullptr;
}
