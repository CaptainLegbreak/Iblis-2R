import itertools,sys; sys.path.insert(0,'/root/s/tx'); import g7,g7b
C=open('/home/claude/iblis-2r/work/140774F60/candidate.cpp').read()
C=C.replace('bool sub_0000000140774F60(','__declspec(noinline) bool sub_0000000140774F60(')
def fix(t):
    a=t.index('struct View_140776040'); b=t.index('struct Pool_140776040')
    t=t[:a]+C+'\n'+t[b:]
    t=t.replace('bool sub_0000000140774F60(const Text_140776040& tText, const View_140776040& tView);   // 0x0000000140774F60\n','')
    t=t.replace('Text_140776040** ppPages;               // 0x18','Entry_140776040** ppPages;              // 0x18').replace('Text_140776040& Get','Text_140774F60& Get').replace('return ppPages[n >> 7][n & 0x7F];','return ppPages[n >> 7][n & 0x7F].tText;')
    t=t.replace('struct Pool_140776040\n','struct Entry_140776040\n{\n    Text_140774F60 tText;                   // 0x00\n    void* pOther;                           // 0x08\n};\nstruct Pool_140776040\n',1)
    return t.replace('View_140776040','TextView_140774F60')
def gen():
    for l,t in g7.gen():
        yield 'a'+l,fix(t)
    for l,t in g7b.gen():
        if l[1]!='1' and l[0] in '01': yield 'b'+l,fix(t)
