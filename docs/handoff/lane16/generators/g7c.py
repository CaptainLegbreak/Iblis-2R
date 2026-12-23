import itertools,sys; sys.path.insert(0,'/root/s/tx'); import g7,g7b
C=open('/home/claude/iblis-2r/work/1407E6080/candidate.cpp').read()
C=C.replace('bool sub_00000001407E6080(','__declspec(noinline) bool sub_00000001407E6080(')
def fix(t):
    a=t.index('struct View_1407E7160'); b=t.index('struct Pool_1407E7160')
    t=t[:a]+C+'\n'+t[b:]
    t=t.replace('bool sub_00000001407E6080(const Text_1407E7160& tText, const View_1407E7160& tView);   // 0x00000001407E6080\n','')
    t=t.replace('Text_1407E7160** ppPages;               // 0x18','Entry_1407E7160** ppPages;              // 0x18').replace('Text_1407E7160& Get','Text_1407E6080& Get').replace('return ppPages[n >> 7][n & 0x7F];','return ppPages[n >> 7][n & 0x7F].tText;')
    t=t.replace('struct Pool_1407E7160\n','struct Entry_1407E7160\n{\n    Text_1407E6080 tText;                   // 0x00\n    void* pOther;                           // 0x08\n};\nstruct Pool_1407E7160\n',1)
    return t.replace('View_1407E7160','TextView_1407E6080')
def gen():
    for l,t in g7.gen():
        yield 'a'+l,fix(t)
    for l,t in g7b.gen():
        if l[1]!='1' and l[0] in '01': yield 'b'+l,fix(t)
