from atom import w
import itertools
v='1402352A0'
UP="inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }\ninline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }\n"
UP2="inline bool IsUpper(int c) { return !(c < 'A' || c > 'Z'); }\ninline unsigned char Lower(int c) { return (unsigned char)(IsUpper(c) ? c + 0x20 : c); }\n"
H='''#include <string.h>
int sub_000000014013E1B0(const char* szSource, int nUnknown, char* szDest, int nDestSize, void* pUnknown, int nFlags);   // 0x000000014013E1B0
int sub_00000001407D7D80(unsigned long long nKey, void* pArg);   // 0x00000001407D7D80
int sub_00000001407D7CE0(unsigned long long nKey, void* pArg);   // 0x00000001407D7CE0
void sub_0000000140235860(int nError, const char* szCommand);   // 0x0000000140235860
struct Text_1402352A0
{
    const char* szText;                     // 0x00
};

'''
SP=["inline bool IsSpace(char c) { return c == ' ' || (c >= '\\t' && c <= '\\r'); }\n","inline bool IsSpace(unsigned char c) { return c == ' ' || (c >= '\\t' && c <= '\\r'); }\n","inline bool IsSpace(char c) { return c == ' ' || (unsigned char)(c - 9) <= 4; }\n"]
CM='''// Compares at most the given number of characters of two texts without regard to the case of the letters A to Z.
%s int CompareFront(const char* sz1, const char* sz2, unsigned long long nLimit)
{
    while (nLimit-- != 0)
    {
        const int n1 = (unsigned char)Lower(*sz1++);
        const int n2 = (unsigned char)Lower(*sz2++);
        if (n1 == 0 || n1 != n2)
            return n1 - n2;
    }
    return 0;
}
'''
BD=['''    while (p && *p && IsSpace(*p))
        ++p;
    if ((CompareFront(p, "/", 1) == 0 && !(++p && IsSpace(*p))) || bHelp)
    {
''','''    while (p && *p && IsSpace(*p))
        ++p;
    bool bCommand = false;
    if (CompareFront(p, "/", 1) == 0)
    {
        ++p;
        if (!p || !IsSpace(*p))
            bCommand = true;
    }
    if (bCommand || bHelp)
    {
''']
for u,sp,b,fi in itertools.product((UP,UP2),range(3),range(2),('inline','__forceinline')):
    s=H+u+SP[sp]+CM%fi+f'''
// Runs a chat line as a command: one that starts with a slash, or any line when the help is asked for. Says whether
// the line was a command.
// 0x00000001402352A0
bool sub_00000001402352A0(unsigned long long* pKey, const Text_1402352A0* pLine, bool bHelp)
{{
    char szLine[0x401] = {{}};
    if (pLine)
        sub_000000014013E1B0(pLine->szText, 0, szLine, sizeof(szLine), nullptr, 13);
    char* p = szLine;
{BD[b]}        if (bHelp)
        {{
            if (const int nError = sub_00000001407D7D80(*pKey, p))
                sub_0000000140235860(nError, "ExecuteCommandHelp");
        }}
        else
        {{
            if (const int nError = sub_00000001407D7CE0(*pKey, p))
                sub_0000000140235860(nError, "ExecuteCommandText");
        }}
        return true;
    }}
    return false;
}}
'''
    w(v,f"a{int(u is UP2)}{sp}{b}{int(fi!='inline')}",s)
v='1407D8AC0'
ST=f'''struct IAllocator_415AEB00
{{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
}};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Param2_140069E00 {{ unsigned long long value; }};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nLength);   // 0x0000000140069E00
int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);   // 0x0000000140BC5FB0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_{v}
{{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_{v}(const char* pText, unsigned long long nLength) {{ sub_000000014005CDA0((String_140035890*)this, pText, nLength); }}
    ~String_{v}()
    {{
        if (!bLocal)
        {{
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }}
    }}
    String_{v}& operator=(const String_{v}& tOther)
    {{
        sub_0000000140069E00((String_140035890*)this, tOther.pData, {{ tOther.nSize }});
        return *this;
    }}
}};
struct Alias_{v}
{{
    String_{v} tName;                 // 0x00
    char unk0x28[0x10];
}};
struct Command_{v}
{{
    char unk0x00[0xB0];
    const char* szName;                     // 0xB0
    char unk0xB8[0xE8 - 0xB8];
    Alias_{v}* pAliases;              // 0xE8
    unsigned long long nAliases;            // 0xF0
}};
struct Commands_{v}
{{
    Command_{v}** ppCommands;         // 0x00
    unsigned long long nCommands;           // 0x08

    bool GetAlias(unsigned long long nCommand, unsigned long long nAlias, String_{v}& tAlias) const
    {{
        const Command_{v}* pCommand = ppCommands[nCommand];
        if (nAlias >= pCommand->nAliases)
            return false;
        tAlias = pCommand->pAliases[nAlias].tName;
        return true;
    }}
}};

'''
CE=['''// Says whether two texts are equal but for the case of the letters A to Z.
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
''','''// Compares two texts without regard to the case of the letters A to Z.
inline int CompareNoCase(const char* sz1, const char* sz2)
{
    unsigned char n1, n2;
    do
    {
        n1 = Lower(*sz1++);
        n2 = Lower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 - n2;
}
inline bool EqualNoCase(const char* sz1, const char* sz2) { return CompareNoCase(sz1, sz2) == 0; }
''']
LP=['''            unsigned long long nAlias = 0;
            while (!bFound && nAlias < nAliases && pThis->GetAlias(i, nAlias++, tAlias))
                bFound = EqualNoCase(szName, tAlias.pData);
''','''            for (unsigned long long nAlias = 0; !bFound && nAlias < nAliases; ++nAlias)
            {
                if (!pThis->GetAlias(i, nAlias, tAlias))
                    break;
                bFound = EqualNoCase(szName, tAlias.pData);
            }
''']
for u,c,l in itertools.product((UP,UP2),range(2),range(2)):
    w(v,f"a{int(u is UP2)}{c}{l}",ST+u+CE[c]+f'''
// Finds a command by its name or one of its other names.
// 0x00000001407D8AC0
Command_{v}* sub_00000001407D8AC0(const Commands_{v}* pThis, const char* szName)
{{
    if (!szName)
        return nullptr;
    for (unsigned long long i = 0; i < pThis->nCommands; ++i)
    {{
        const Command_{v}* pCommand = pThis->ppCommands[i];
        if (pCommand)
        {{
            bool bFound = sub_0000000140BC5FB0(szName, pCommand->szName) == 0;
            const unsigned long long nAliases = pCommand->nAliases;
            String_{v} tAlias("", 0);
{LP[l]}            if (bFound)
                return pThis->ppCommands[i];
        }}
    }}
    return nullptr;
}}
''')
