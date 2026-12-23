from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
R="    Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, pItem ? pItem->dwClassId : -1);\n"
R2="    int nClassId = -1;\n    if (pItem)\n        nClassId = pItem->dwClassId;\n    Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, nClassId);\n"
s=open(W+'1403C59D0/a0.cpp').read(); s=rep(s,R,R2)
E1=s[s.index("    if (!pEntry)"):s.rindex("}")]
s1=s.replace(E1,"    bool bStarted = false;\n    if (pEntry)\n    {\n        sub_0000000140338EA0(pGame, pEntry, 2);\n        sub_000000014033F8E0(pGame);\n        bStarted = true;\n    }\n    return bStarted;\n")
s2=s.replace(E1,"    if (!pEntry)\n        return false;\n    sub_0000000140338EA0(pGame, pEntry, 2);\n    sub_000000014033F8E0(pGame);\n    return true;\n")
i=s.index("    BucketTable_1403C59D0 tFirst;"); 
hdr=s.index("// Picks an entry")
body=s[i:s.index(E1)]+"    if (!pEntry)\n        return false;\n    sub_0000000140338EA0(pGame, pEntry, 2);\n    sub_000000014033F8E0(pGame);\n    return true;\n"
s3=s[:hdr]+"inline bool Start_1403C59D0(Game* pGame, D2UnitStrc* pUnit, int nLevel)\n{\n"+body+"}\n\n"+s[hdr:i]+"    return Start_1403C59D0(pGame, pUnit, nLevel);\n}\n"
G="    if (!nLevel || !sub_0000000140338D90(pGame))\n        return false;\n"
for n,x in enumerate((s1,s2,s3)): w('1403C59D0',f'b{n}',x); w('1403C59D0',f'b{n}x',rep(x,G,"    if (nLevel == 0)\n        return false;\n    if (!sub_0000000140338D90(pGame))\n        return false;\n"))
R="    "+R.replace("\n","\n"); R2q="".join("        "+l[4:]+"\n" for l in R2.splitlines())
s=open(W+'1403C5870/a0.cpp').read(); w('1403C5870','b0',rep(s,"    "+"    Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, pItem ? pItem->dwClassId : -1);\n",R2q))
