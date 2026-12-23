"""ck.py VA BODY.txt OUT: state-casting kit (types and helpers of the curse family) + body template"""
import sys,re
s=open('/home/user/v/at/ba10.cpp').read()
i=s.index("// Confuses one unit in range")
pre=s[:i].replace('{{','{ {').replace('}}','} }').replace('||','|\\\n|')
pre=pre.replace("    char pA0[2];\n    short wAuraTargetState;","    short wAuraState;                       // 0xA0\n    short wAuraTargetState;")
pre=pre.replace("    char p2D4[0xFC4];","    char p2D4[0xF94];\n    int nOverlayTxtRecordCount;             // 0x1268\n    char p126C[0x2C];")
assert '    char pB4[0xDC];' in pre
pre=pre.replace('    char pB4[0xDC];','    char pB4[6];\n    short wPassiveStat[14];                 // 0xBA\n    char pD6[2];\n    unsigned int dwPassiveCalc[14];         // 0xD8\n    char p110[0x80];')
assert '    unsigned int dwCalc[4];                 // 0x190\n' in pre
pre=pre.replace('    unsigned int dwCalc[4];                 // 0x190\n','    unsigned int dwCalc[4];                 // 0x190\n    char p1A0[0x18];\n    short w1B8;                             // 0x1B8\n')
pre+='''typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
int sub_00000001403ADA40(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, CURSECALLBACK pfCallback, void* pArg);   // 0x00000001403ADA40
inline unsigned int GetOwnerGuidB(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwOwnerGUID; }
inline int GetOwnerGuid(D2UnitStrc* pUnit)
{
    int nGuid = -1;
    if (pUnit)
        nGuid = pUnit->dwOwnerGUID;
    return nGuid;
}
'''
pre=re.sub(r'\bownerType\b','nOwnerType',pre); pre=re.sub(r'\bownerId\b','nOwnerId',pre)
pre=pre.replace('nOwnerGuid;                         // 0x12C','dwOwnerGUID;                        // 0x12C')
if 'FORCEDEAD' in open(sys.argv[2]).read(): pre=pre.replace('inline int IsDead(','__forceinline int IsDead(')
if 'DEADB' in open(sys.argv[2]).read(): pre=pre.replace('__forceinline int IsDead(','__forceinline bool IsDead(').replace('        return 1;\n    switch','        return true;\n    switch')
if 'REFTAB' in open(sys.argv[2]).read(): pre=pre.replace('DATATBLS_GetDataTables(unsigned char nVersion)','DATATBLS_GetDataTables(const unsigned char& nVersion)')
open(sys.argv[3],'w').write(pre+open(sys.argv[2]).read().replace('REFTAB\n','').replace('FORCEDEAD\n','').replace('DEADB\n','').replace('@',sys.argv[1]))
