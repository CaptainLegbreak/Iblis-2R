#!/usr/bin/env python3
"""Rewrites a source that matched build 95032 for the changes several functions share in 91923 (docs/MATCHING_LESSONS.md, "What changed
between 95032 and 91923").

  shared_changes.py <in.cpp> <out.cpp>

The result is a draft: compare it with match.py and read it before you submit it."""
import re, sys


def unit(t):
    m=re.search(r'(?m)^[ \t]*([\w ]+?[ *]+)sub_0000000140067470\(([^()\n]*,[^()\n]*)\);[ \t]*//[ \t]*0x0*140067470[ \t]*$',t)
    if not m or m[2].count(',')!=1: return t
    T=m[1].strip()
    if not T.endswith('*'): return t
    pre,post=t[:m.start()],t[m.end():]
    dc='''// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
%s sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline %s CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}'''%(T,T)
    return pre+dc+re.sub(r'\bsub_0000000140067470\b','CLIENT_FindUnit',post)
def feat(t):
    m=re.search(r'(?m)^[ \t]*(?:bool|int|char|unsigned char) sub_00000001400A03E0\((?:int|unsigned int)[^()\n]*\);[ \t]*//[^\n]*$',t)
    if not m: return t
    dc='''extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }'''
    return t[:m.start()]+dc+re.sub(r'\bsub_00000001400A03E0\b','IsFeatureEnabled',t[m.end():])
def remcb(t):
    m=re.search(r'(?m)^[ \t]*void sub_0000000140255AD0\([^\n]*;[ \t]*//[^\n]*$',t)
    if not m: return t
    dc='''struct StatListCallback_140255AD0
{
    char unk0x00[0x80];
    void* pfnOnRemove;                      // 0x80
};
template<class List, class Callback>
inline void STATLIST_SetRemoveCallback(List* pList, Callback pfnRemove)
{
    reinterpret_cast<StatListCallback_140255AD0*>(pList)->pfnOnRemove = reinterpret_cast<void*>(pfnRemove);
}'''
    return t[:m.start()]+dc+re.sub(r'\bsub_0000000140255AD0\b','STATLIST_SetRemoveCallback',t[m.end():])
def packet(t):
    M=list(re.finditer(r'(?m)^[ \t]*(?:void|int|bool) sub_0000000140120D50\(([^()\n]*)\);[ \t]*//[^\n]*$',t))
    if len(M)!=1: return t
    m=M[0]; P=[x.strip() for x in m[1].split(',')]; T=[]
    for x in P:
        q=re.match(r'((?:const |unsigned |signed )*(?:char|short|int|long long|long|float|bool))(?:\s+(\w+))?$',x)
        if not q: return t
        T.append(q[1].replace('const ',''))
    if len(T)==2 and 'char' not in T[0]: return t
    T[0]='unsigned char'
    f=['nCommand','nArg1','nArg2','nArg3','nArg4'][:len(T)]
    dc='void sub_0000000140120D50(const void* pPacket, int nSize);   // 0x0000000140120D50\n#pragma pack(push, 1)\nstruct Packet_140120D50\n{\n'+''.join('    %s %s;\n'%(a,b) for a,b in zip(T,f))+'};\n#pragma pack(pop)\ninline void CLIENT_SendCommand('+', '.join('%s %s'%(a,b) for a,b in zip(T,f))+')\n{\n    Packet_140120D50 tPacket;\n'+''.join('    tPacket.%s = %s;\n'%(b,b) for b in f)+'    sub_0000000140120D50(&tPacket, sizeof(tPacket));\n}'
    return t[:m.start()]+dc+re.sub(r'\bsub_0000000140120D50\b','CLIENT_SendCommand',t[m.end():])
def args(t,e):
    """argument spans of the call whose '(' ends at e; end index of ')'"""
    d=0; at=[e]; q=None
    while e<len(t):
        ch=t[e]
        if q:
            if ch=='\\': e+=1
            elif ch==q: q=None
        elif ch in '"\'': q=ch
        elif ch in '([{': d+=1
        elif ch in ')]}':
            if d==0: break
            d-=1
        elif ch==',' and d==0: at.append(e+1)
        e+=1
    at.append(e+1); return [t[at[i]:at[i+1]-1] for i in range(len(at)-1)],e
def quest(t):
    if '14031BB80' not in t: return t
    D=list(re.finditer(r'(?m)^[ \t]*void (\w+)\(([^()\n]*)\);[ \t]*//[ \t]*0x0*14031BB80[ \t]*$',t))
    if not D: return t
    logs=[m[1] for m in D if m[2].count(',')==3]; states=[m[1] for m in D if m[2].count(',')==1]; G=None
    for m in D:
        if m[2].count(',')==3: G=m[2].split(',')[0].strip().split('*')[0].strip()
    first=True; out=t
    log=logs[0] if logs else 'LogQuest'; G=G or 'QuestGame_14031BB80'
    dc=('' if logs else 'struct %s;\n'%G)+'void %s(%s* pGame, const char* szMessage);   // 0x000000014031BB80\n// iblis: differs the state logger paired with this address is inlined here; this is the function it calls\n'%(log,G)
    if states:
        dc+="""void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    %s* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void %s(%s* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %%d\\n", nState);
    %s(pQuestData->pGame, szMessage);
}"""%(G,states[0],([m[2].split(",")[0].split("*")[0].strip() for m in D if m[1]==states[0]]+["void"])[0],log)
    for m in D[::-1]:
        t=t[:m.start()]+('@@DECL@@' if m is D[0] else '')+t[m.end():]
    for nm in logs:
        for c in list(re.finditer(r'\b%s\('%nm,t))[::-1]:
            A,e=args(t,c.end())
            if len(A)==4: t=t[:c.end()]+','.join(A[:2])+t[e:]
    t=re.sub(r'if ?\((?:questDebug|\(\*\(int32_t\*\)&questDebug\)|g_\w*14[0-9A-F]{7})\)(\s*)(?=(?:%s)\()'%('|'.join(logs) or 'zz'),r'\1',t)
    if t.count('questDebug')==1: t=re.sub(r'(?m)^[^\n]*extern[^\n]*questDebug[^\n]*\n','',t)
    return t.replace('@@DECL@@',dc)
def rule(t,addr,sig,new,name):
    """the declaration of `addr` (a regular expression after its marker's line start) becomes `new`; its calls become `name`"""
    M=list(re.finditer(r'(?m)^[ \t]*'+sig+r';[ \t]*//[ \t]*0x0*'+addr+r'[ \t]*$(\n[ \t]*// iblis: differs[^\n]*)?',t,flags=re.I))
    if len(M)!=1: return t
    m=M[0]; u=t[:m.start()]+'@@R@@'+t[m.end():]
    u=re.sub(r'\bsub_0*'+addr+r'\b',name,u,flags=re.I)
    return u.replace('@@R@@',new)
def more(t):
    has='UnitHashTable_140067470' in t
    tab='' if has else """struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
"""
    t=rule(t,'140067700',r'void sub_0000000140067700\((?:unsigned|unsigned int|int)(?: \w+)?, ?(?:unsigned char|int)(?: \w+)?\)',tab+"""void sub_0000000140067700(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    sub_0000000140067700(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}""",'CLIENT_RemoveUnit')
    t=rule(t,'1400F5790',r'int sub_00000001400F5790\(int(?: \w+)?\)',"""struct OwnerRecord_1400F5790
{
    char unk0x00[0x0C];
    int nOwnerId;                           // 0x0C
};
OwnerRecord_1400F5790* sub_00000001400F5790(int nUnitId);   // 0x00000001400F5790
inline int CLIENT_GetOwnerId(int nUnitId)
{
    OwnerRecord_1400F5790* pRecord = sub_00000001400F5790(nUnitId);
    return pRecord ? pRecord->nOwnerId : -1;
}""",'CLIENT_GetOwnerId')
    t=rule(t,'140111770',r'int sub_0000000140111770\(int \w+, ?int \w+, ?int \w+\)',"""struct Relation_140111770
{
    int unk0x00;
    int nFlags;                             // 0x04
};
Relation_140111770* sub_0000000140111770(int nOwner, int nOther);   // 0x0000000140111770
inline int CLIENT_CheckRelation(int nOwner, int nOther, int nMask)
{
    Relation_140111770* pRelation = sub_0000000140111770(nOwner, nOther);
    return pRelation ? pRelation->nFlags & nMask : 0;
}""",'CLIENT_CheckRelation')
    t=rule(t,'14015FE80',r'int sub_000000014015FE80\((?:void)?\)',"""extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
inline int CLIENT_GetInputMode() { return g_0000000141DEBBA8; }""",'CLIENT_GetInputMode')
    if '140226B90' in t:
        u=re.sub(r'(?m)^([ \t]*)int (\w+) = -1;\n[ \t]*if \((\w+)\)\n[ \t]*\2 = \3->(\w+);',r'\1D2_ASSERT(\3);\n\1int \2 = \3->\4;',t)
        u=re.sub(r'(?m)^([ \t]*)((?:const )?int \w+) = (\w+) \? \3->(\w+) : -1;',r'\1D2_ASSERT(\3);\n\1\2 = \3->\4;',u)
        if u!=t and 'D2Assert.h' not in u:
            i=0
            for k in u.split('\n'):
                if k.startswith('//') or not k.strip(): i+=len(k)+1
                else: break
            u=u[:i]+'#include "D2Assert.h"\n'+u[i:]
        t=u
    return t
def more2(t):
    t=rule(t,'140180070',r'(?:void|D2QuestRecordStrc)\* sub_0000000140180070\((?:void)?\)',"""extern void* g_0000000141DEBD08;   // 0x0000000141DEBD08
inline void* CLIENT_GetQuestRecord() { return g_0000000141DEBD08; }""",'CLIENT_GetQuestRecord') if 'D2QuestRecordStrc* sub_0000000140180070' not in t else rule(t,'140180070',r'D2QuestRecordStrc\* sub_0000000140180070\((?:void)?\)',"""extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08
inline D2QuestRecordStrc* CLIENT_GetQuestRecord() { return g_0000000141DEBD08; }""",'CLIENT_GetQuestRecord')
    if '140127B10' in t: t=re.sub(r'\* ?1000 ?/ ?25\b','* 40',t)
    if '140BB2850' in t:
        D=re.search(r'(?m)^[ \t]*void sub_0000000140BB2850\([^\n]*\n(?:[ \t]*// iblis: differs[^\n]*\n)?',t)
        P=list(re.finditer(r'\bPushBack\(const [\w:]+ ?& ?(\w+)\)[^{;]*\{',t))
        if D and P:
            for m in P[::-1]:
                d=1; e=m.end()
                while d and e<len(t): d+={'{':1,'}':-1}.get(t[e],0); e+=1
                if 'sub_0000000140BB2850' in t[m.end():e]:
                    ind=re.search(r'[ \t]*$',t[:e-1])[0]; t=t[:m.end()]+'\n'+ind+'    sub_0000000141094FA0(this, &%s);\n'%m[1]+ind+t[e-1:]
            dc='void sub_0000000141094FA0(void* pVector, const void* pElement);   // 0x0000000141094FA0\n'
            t=t[:D.start()]+dc+(t[D.start():] if len(re.findall('sub_0000000140BB2850',t))>1 else t[D.end():])
    return t
if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    text = open(sys.argv[1], errors='surrogateescape').read()
    open(sys.argv[2], 'w', errors='surrogateescape').write(more2(more(quest(packet(remcb(feat(unit(text))))))))
