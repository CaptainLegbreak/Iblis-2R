import sys,itertools; sys.path.insert(0,'/root/s/tx'); import f03000_4 as a4
D='Text_140F03000 sub_0000000140F035D0(const Text_140F03000& tFile, const Format_140F02E80& tFormat, void* pArg4);   // 0x0000000140F035D0'
def gen():
    for l,t in a4.gen():
        if ' s0 n0' in l and ' m0' in l and (' k0 N' in l or ' k2 N' in l):
            assert D in t
            u=t.replace(D,'void Work(Text_140F03000* pOut, const void* p, int a, int b, int c, void* pArg4);\nstatic __declspec(noinline) Text_140F03000 sub_0000000140F035D0(const Text_140F03000& tFile, const Format_140F02E80& tFormat, void* pArg4)\n{\n    Text_140F03000 tOut;\n    Work(&tOut, tFile.tRef.pShared, *(const int*)&tFormat, tFormat.n4, tFormat.n8, pArg4);\n    Work(&tOut, tFile.tRef.pShared, 1, tFormat.n4, tFormat.n8, pArg4);\n    return tOut;\n}\n')
            yield l,u
