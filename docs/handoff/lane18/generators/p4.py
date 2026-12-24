from atom import w,W
import itertools
v='1401F0550'
s=open(f'{W}{v}/ca0000.cpp').read()
i=s.index("        if (bHelp)\n"); j=s.index("    }\n    return false;\n}")
A="const int nError = sub_0000000140766C60(*pKey, p)"; B="const int nError = sub_0000000140766BC0(*pKey, p)"
F=[f'''        if (bHelp)
        {{
            if ({A})
                sub_00000001401F0B10(nError, "ExecuteCommandHelp");
            return true;
        }}
        if ({B})
            sub_00000001401F0B10(nError, "ExecuteCommandText");
        return true;
''',f'''        if (!bHelp)
        {{
            if ({B})
                sub_00000001401F0B10(nError, "ExecuteCommandText");
        }}
        else
        {{
            if ({A})
                sub_00000001401F0B10(nError, "ExecuteCommandHelp");
        }}
        return true;
''',f'''        if (!bHelp)
        {{
            if ({B})
                sub_00000001401F0B10(nError, "ExecuteCommandText");
            return true;
        }}
        if ({A})
            sub_00000001401F0B10(nError, "ExecuteCommandHelp");
        return true;
''',f'''        if (bHelp)
        {{
            {A};
            if (nError != 0)
                sub_00000001401F0B10(nError, "ExecuteCommandHelp");
            return true;
        }}
        else
        {{
            {B};
            if (nError != 0)
                sub_00000001401F0B10(nError, "ExecuteCommandText");
            return true;
        }}
''']
for k,f in enumerate(F): w(v,f'd{k}',s[:i]+f+s[j:])
UP="inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }\ninline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }\n"
EQ='''// Compares two texts without regard to the case of the letters A to Z.
inline int CompareNoCase(const char* sz1, const char* sz2)
{
    %s n1, n2;
    do
    {
        n1 = %sLower(*sz1++);
        n2 = %sLower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 - n2;
}
'''
E1=EQ%('int','(unsigned char)','(unsigned char)'); E2=EQ%('unsigned char','','')
v='1407680E0'
h=open('/home/claude/iblis-2r/queue/matched/1401F2A20/candidate.cpp').read()
h=h.replace("1401F2A20",v)
a=h.index("// Grows the storage"); g=h[a:]; h=h[:a]
g=g.replace("// 0x00000001407680E0\nvoid Vector_1407680E0::Reserve","inline void Vector_1407680E0::Reserve").replace("sizeof(String_1400357E0), 0x10)","sizeof(String_1400357E0), 8)")
h=h.replace("    void Reserve(unsigned long long nRequired);","    void Reserve(unsigned long long nRequired);\n    void Add(const char* pText);")
h2=h.replace("    char aRest[0x20];\n","    char aRest[0x20];\n",1)
ADD='''
String_1400357E0* sub_0000000140142F00(String_1400357E0* pString, const char* pText);   // 0x0000000140142F00
inline void Vector_1407680E0::Add(const char* pText)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    sub_0000000140142F00(&pData[nSize], pText);
    ++nSize;
}
struct Command_1407680E0
{
    char unk0x00[0xE8];
    Vector_1407680E0 tAliases;              // 0xE8
};

'''
LP=['''    bool bFound = false;
    const unsigned long long nAliases = pCommand->tAliases.nSize;
    for (unsigned long long i = 0; i < nAliases && !bFound; ++i)
        bFound = CompareNoCase(szAlias, pCommand->tAliases.pData[i].pData) == 0;
    if (bFound)
        return 8;
''','''    bool bFound = false;
    for (unsigned long long i = 0, nAliases = pCommand->tAliases.nSize; i < nAliases; ++i)
    {
        if (bFound)
            break;
        bFound = CompareNoCase(szAlias, pCommand->tAliases.pData[i].pData) == 0;
    }
    if (bFound)
        return 8;
''']
G2=['''        const unsigned long long nOld = nCapacity;
        unsigned long long nGrow = nOld >> 1;
        if (nOld + nGrow < nRequired)
            nGrow = nRequired - nOld;
        const unsigned long long nNew = nOld + nGrow;
''','''        unsigned long long nGrow = nCapacity >> 1;
        if (nCapacity + nGrow < nRequired)
            nGrow = nRequired - nCapacity;
        const unsigned long long nNew = nCapacity + nGrow;
''']
O="        unsigned long long nNew = (nCapacity >> 1) + nCapacity;\n        if (nNew < nRequired)\n            nNew = nRequired;\n"; assert O in g
for x,gg in enumerate((g,g.replace(O,G2[0]),g.replace(O,G2[1]))):
    for l in(0,1):
        for e,ee in enumerate((E1,E2)):
            w(v,f'a{x}{l}{e}',h+gg+ADD+UP+ee+f'''
// Gives a command one more name. 8 when it has that name already, else 0.
// 0x00000001407680E0
int sub_00000001407680E0(Command_1407680E0* pCommand, const char* szAlias)
{{
{LP[l]}    pCommand->tAliases.Add(szAlias);
    return 0;
}}
''')
v='140CC40E0'
q=open('/home/claude/iblis-2r/queue/matched/1405222A0/candidate.cpp').read()
a=q.index("__forceinline const char* FindExtension_1405222A0"); FX=q[a:q.index("\n}\n",a)+3].replace("FindExtension_1405222A0","FindExtension")
MAIN='''int sub_00000001407AB910(char* szBuffer, const char* szFormat, ...);   // 0x00000001407AB910

struct File_140CC40E0
{
    char unk0x00[0x10];
    unsigned long long nSize;               // 0x10
    char unk0x18[0x08];
    const char* szName;                     // 0x20
};
struct Folder_140CC40E0
{
    char unk0x000[0x360];
    File_140CC40E0** ppFiles;               // 0x360
    unsigned long long nFiles;              // 0x368
};
// Looks for the saved game of the character with the given name.
struct HasCharacter_140CC40E0
{
    const char* const* pszName;             // 0x00
};

%s
// Where a file name's extension starts, or its end when it has none; a leading dot is part of the name.
%s
// Says whether the folder holds the saved game (.d2s) of the character.
// 0x0000000140CC40E0
bool sub_0000000140CC40E0(const HasCharacter_140CC40E0* pThis, const Folder_140CC40E0* pFolder)
{
    for (File_140CC40E0 *const *p = pFolder->ppFiles, *const *pEnd = pFolder->ppFiles + pFolder->nFiles; p != pEnd; ++p)
    {
        if ((*p)->nSize > 0)
        {
            const char* szFile = (*p)->szName;
            if (CompareNoCase(FindExtension(szFile), ".d2s") == 0)
            {
                char szCharacter[0x40] = {};
                sub_00000001407AB910(szCharacter, "%%s", szFile);
                *(char*)FindExtension(szCharacter) = 0;
                if (CompareNoCase(szCharacter, *pThis->pszName) == 0)
                    return true;
            }
        }
    }
    return false;
}
'''
for e,ee in enumerate((E1,E2)): 
    for f,ff in enumerate((FX,FX.replace("__forceinline","inline"))): w(v,f'a{e}{f}',MAIN%(UP+ee,ff))
