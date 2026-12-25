# unit.py VA.. : 0x140067470 takes the hash table, the bucket, the id and the type in 91923; the caller's own inline helper works them out
import re,sys
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v; s=open(p).read()
    m=re.search(r"(?P<t>[\w ]+\*) ?sub_0000000140067470\((?:unsigned )?int \w+, (?:unsigned )?int \w+\);[^\n]*\n",s)
    if not m: print(v,'no old declaration'); continue
    t=m['t']; s=s.replace(m[0],'@@DECL@@',1).replace(m[0],'')
    s=re.sub(r"\bsub_0000000140067470\(","GetUnit_140067470(",s)
    s=s.replace('@@DECL@@',"""struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
%s sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline %s GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
"""%(t,t))
    s,n=re.subn(r"(== 3\)\s*\{?\s*return )GetUnit_140067470\(",r"\1GetOtherUnit_140067470(",s)
    if n:
        k=s.index("inline %s GetUnit_140067470"%t); k=s.index("}\n",k)+2
        s=s[:k]+"// The second set of tables, which holds the units that the client makes for itself.\ninline %s GetOtherUnit_140067470(int nUnitId, int nUnitType)\n{\n    return sub_0000000140067470(&g_0000000141DCF310[nUnitType + 6], nUnitId & 0x7F, nUnitId, nUnitType);\n}\n"%t+s[k:]
    m=re.search(r"void (sub_0000000140067700|CUNIT_RemoveClientSideUnit)\((?:unsigned )?int \w+, (?:unsigned )?int \w+\);[^\n]*\n",s)
    if m:
        s=s.replace(m[0],"@@D2@@",1).replace(m[0],"")
        s=re.sub(r"\b%s\("%m[1],"RemoveUnit_140067700(",s)
        s=s.replace("@@D2@@","void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700\ninline void RemoveUnit_140067700(int nUnitId, int nUnitType)\n{\n    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);\n}\n")
    open(p,'w').write(s); print(v,'ok')
