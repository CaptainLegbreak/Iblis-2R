import sys,itertools; sys.path.insert(0,'/root/s/tx'); import f03000_1 as a1, f03000_3 as a3
def gen():
    for l,t in a3.gen():
        if ' k0 o0 ' not in l: continue
        t=t.replace('const View_140F03000& tPath);   // 0x0000000140806D20','const View_140F03000& tPath, int nArg4, int nArg5);   // 0x0000000140806D20').replace('(pFile, tView)','(pFile, tView, 0, 0)')
        for n2,n3,mv in itertools.product((0,1),(0,1),(0,1)):
            u=t
            if n2: u=u.replace('    Text_140F03000 sub_0000000140806D20(','    __declspec(noalias) Text_140F03000 sub_0000000140806D20(')
            if n3: u=u.replace('bool sub_0000000140F02E80(File_','__declspec(noalias) bool sub_0000000140F02E80(File_')
            if mv: u=u.replace('    __forceinline ~Ref_140F03000()','    __forceinline Ref_140F03000(Ref_140F03000&& t) : pShared(t.pShared) { t.pShared = nullptr; }\n    __forceinline ~Ref_140F03000()')
            yield l+' N%d%d m%d'%(n2,n3,mv),u
