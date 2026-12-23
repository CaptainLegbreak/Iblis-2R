from atom import w,W
v='1407D8AC0'
s=open(f'{W}{v}/b2.cpp').read()
D='            String_1407D8AC0 tAlias("", 0);\n'
F="            for (unsigned long long nAlias = 0; !bFound && nAlias < nAliases;)\n"
assert D in s and F in s
s=s.replace(D,'            unsigned long long nAlias = 0;\n'+D).replace(F,"            while (!bFound && nAlias < nAliases)\n")
w(v,'d0',s)
E="    if (!szName)\n        return nullptr;\n    for (unsigned long long i = 0; i < pThis->nCommands; ++i)\n"
R="                return pThis->ppCommands[i];\n        }\n    }\n    return nullptr;\n}"
assert E in s and R in s
w(v,'d1',s.replace(E,"    if (szName)\n    {\n    for (unsigned long long i = 0; i < pThis->nCommands; ++i)\n").replace(R,"                return pThis->ppCommands[i];\n        }\n    }\n    }\n    return nullptr;\n}"))
w(v,'d2',s.replace(E,"    Command_1407D8AC0* pResult = nullptr;\n    if (!szName)\n        return pResult;\n    for (unsigned long long i = 0; i < pThis->nCommands; ++i)\n").replace(R,"            {\n                pResult = pThis->ppCommands[i];\n                break;\n            }\n        }\n    }\n    return pResult;\n}"))
w(v,'d3',s.replace(E,"    if (!szName)\n        return nullptr;\n    if (pThis->nCommands == 0)\n        return nullptr;\n    for (unsigned long long i = 0; i < pThis->nCommands; ++i)\n"))
# command found by a lookup member that takes the string by value of the name
w(v,'d4',s.replace("const Commands_1407D8AC0* pThis","Commands_1407D8AC0* pThis"))
w(v,'d5',s.replace("(szName, pCommand->szName) == 0","(szName, pThis->ppCommands[i]->szName) == 0"))
