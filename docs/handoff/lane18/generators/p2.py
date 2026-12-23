from atom import w,W
v='1402352A0'
for b in('a0000','a0010'):
    s=open(f'{W}{v}/{b}.cpp').read()
    w(v,'b'+b,s.replace("(CompareFront(p,","(p && CompareFront(p,").replace("CompareFront(p, \"/\", 1) == 0)\n    {","CompareFront(p, \"/\", 1) == 0)\n    {"))
    t=s.replace("if ((CompareFront(p, \"/\", 1) == 0 && !(++p && IsSpace(*p))) || bHelp)","if ((p && CompareFront(p, \"/\", 1) == 0 && (!++p || !IsSpace(*p))) || bHelp)")
    if t!=s: w(v,'c'+b,t)
v='1407D8AC0'
s=open(f'{W}{v}/a000.cpp').read()
L='''            unsigned long long nAlias = 0;
            while (!bFound && nAlias < nAliases && pThis->GetAlias(i, nAlias++, tAlias))
                bFound = EqualNoCase(szName, tAlias.pData);
'''; assert L in s
A="            bool bFound = sub_0000000140BC5FB0(szName, pCommand->szName) == 0;\n            const unsigned long long nAliases = pCommand->nAliases;\n            String_1407D8AC0 tAlias(\"\", 0);\n"
assert A in s
w(v,'b0',s.replace(A+L,A.replace('            String_1407D8AC0 tAlias("", 0);\n','            unsigned long long nAlias = 0;\n            String_1407D8AC0 tAlias("", 0);\n')+L.split("\n",1)[1]))
w(v,'b1',s.replace(L,'''            unsigned long long nAlias = 0;
            while (!bFound && nAlias < nAliases)
            {
                if (!pThis->GetAlias(i, nAlias++, tAlias))
                    break;
                bFound = EqualNoCase(szName, tAlias.pData);
            }
'''))
w(v,'b2',s.replace(L,'''            for (unsigned long long nAlias = 0; !bFound && nAlias < nAliases;)
            {
                const unsigned long long nThis = nAlias++;
                if (nThis >= pThis->ppCommands[i]->nAliases)
                    break;
                tAlias = pThis->ppCommands[i]->pAliases[nThis].tName;
                bFound = EqualNoCase(szName, tAlias.pData);
            }
'''))
w(v,'b3',s.replace("bool GetAlias(unsigned long long nCommand, unsigned long long nAlias, String_1407D8AC0& tAlias) const\n    {","bool GetAlias(unsigned long long nCommand, unsigned long long nAlias, String_1407D8AC0* pAlias) const\n    {").replace("        tAlias = pCommand->pA","        *pAlias = pCommand->pA").replace("nAlias++, tAlias)","nAlias++, &tAlias)"))
# whole body nested in if (szName)
import re
for b in('b0','b1','b2'):
    t=open(f'{W}{v}/{b}.cpp').read()
    w(v,b+'n',t.replace("    if (!szName)\n        return nullptr;\n    for (","    if (szName)\n    for ("))
    w(v,b+'v',t.replace("    if (!szName)\n        return nullptr;\n    for (unsigned long long i = 0;","    if (!szName)\n        return nullptr;\n    unsigned long long i = 0;\n    for (;"))
