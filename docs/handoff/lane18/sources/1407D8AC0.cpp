struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nLength);   // 0x00000001400648B0
int sub_0000000140B4BC10(const char* szFirst, const char* szSecond);   // 0x0000000140B4BC10

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_1407679A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1407679A0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~String_1407679A0()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1407679A0& operator=(const String_1407679A0& tOther)
    {
        sub_00000001400648B0((String_1400357E0*)this, tOther.pData, { tOther.nSize });
        return *this;
    }
};
struct Alias_1407679A0
{
    String_1407679A0 tName;                 // 0x00
    char unk0x28[0x10];
};
struct Command_1407679A0
{
    char unk0x00[0xB0];
    const char* szName;                     // 0xB0
    char unk0xB8[0xE8 - 0xB8];
    Alias_1407679A0* pAliases;              // 0xE8
    unsigned long long nAliases;            // 0xF0
};
struct Commands_1407679A0
{
    Command_1407679A0** ppCommands;         // 0x00
    unsigned long long nCommands;           // 0x08

    bool GetAlias(unsigned long long nCommand, unsigned long long nAlias, String_1407679A0& tAlias) const
    {
        const Command_1407679A0* pCommand = ppCommands[nCommand];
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
// 0x00000001407679A0
Command_1407679A0* sub_00000001407679A0(const Commands_1407679A0* pThis, const char* szName)
{
    if (!szName)
        return nullptr;
    for (unsigned long long i = 0; i < pThis->nCommands; ++i)
    {
        const Command_1407679A0* pCommand = pThis->ppCommands[i];
        if (pCommand)
        {
            bool bFound = sub_0000000140B4BC10(szName, pCommand->szName) == 0;
            const unsigned long long nAliases = pCommand->nAliases;
            unsigned long long nAlias = 0;
            String_1407679A0 tAlias("", 0);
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
