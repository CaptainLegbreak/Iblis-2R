from atom import w,W
v='1402352A0'
s=open(f'{W}{v}/ca0000.cpp').read()
i=s.index("        if (bHelp)\n"); j=s.index("    }\n    return false;\n}")
A="sub_00000001407D7D80(*pKey, p)"; B="sub_00000001407D7CE0(*pKey, p)"
R="inline void Report(int nError, const char* szCommand)\n{\n    if (nError != 0)\n        sub_0000000140235860(nError, szCommand);\n}\n"
k0=s.index("// Runs a chat line")
F=[(0,f'''        if (bHelp)
        {{
            const int nError = {A};
            if (nError == 0)
                return true;
            sub_0000000140235860(nError, "ExecuteCommandHelp");
            return true;
        }}
        else
        {{
            const int nError = {B};
            if (nError == 0)
                return true;
            sub_0000000140235860(nError, "ExecuteCommandText");
            return true;
        }}
'''),(1,f'''        if (bHelp)
            Report({A}, "ExecuteCommandHelp");
        else
            Report({B}, "ExecuteCommandText");
        return true;
'''),(1,f'''        if (bHelp)
        {{
            Report({A}, "ExecuteCommandHelp");
            return true;
        }}
        Report({B}, "ExecuteCommandText");
        return true;
'''),(0,f'''        int nError;
        if (bHelp)
        {{
            nError = {A};
            if (nError != 0)
                sub_0000000140235860(nError, "ExecuteCommandHelp");
        }}
        else
        {{
            nError = {B};
            if (nError != 0)
                sub_0000000140235860(nError, "ExecuteCommandText");
        }}
        return true;
''')]
for k,(r,f) in enumerate(F): w(v,f'e{k}',s[:k0]+(R if r else '')+s[k0:i]+f+s[j:])
t=s.replace("    char szLine[0x401] = {};","    bool bDone = false;\n    char szLine[0x401] = {};").replace("        return true;\n    }\n    return false;","        bDone = true;\n    }\n    return bDone;")
w(v,'e4',t)
w(v,'e5',s.replace("    if ((p && Comp","    if (!((p && Comp").replace("|| bHelp)\n    {","|| bHelp))\n        return false;\n    {").replace("        return true;\n    }\n    return false;\n","        return true;\n    }\n"))
v='1407D9200'
for x in(0,):
  for l in(0,1):
    s=open(f'{W}{v}/a{x}{l}0.cpp').read()
    O=s[s.index("        IAllocator_415AEB00* pAllocator = "):s.index("        String_140035890* pDest = pNew;")]
    s=s.replace(O,"        String_140035890* pNew = (String_140035890*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(String_140035890), 8);\n")
    w(v,f'b{l}0',s)
    w(v,f'b{l}1',s.replace("    bool bFound = false;\n    for (unsigned long long i = 0, nAliases = pCommand->tAliases.nSize;","    unsigned long long i = 0;\n    bool bFound = false;\n    for (const unsigned long long nAliases = pCommand->tAliases.nSize;").replace("    bool bFound = false;\n    const unsigned long long nAliases = pCommand->tAliases.nSize;\n    for (unsigned long long i = 0;","    unsigned long long i = 0;\n    bool bFound = false;\n    const unsigned long long nAliases = pCommand->tAliases.nSize;\n    for (;"))
