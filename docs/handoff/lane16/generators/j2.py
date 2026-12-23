import itertools
S=open('/root/s/tx/140FA6AF0.cpp').read(); V='140FA6AF0'
D='struct Tag_140FA6AF0 {};'
def gen():
    G=[D,'struct Tag_140FA6AF0 { __forceinline Tag_140FA6AF0() {} };','struct Tag_140FA6AF0 { bool b; __forceinline Tag_140FA6AF0() {} };','struct Tag_140FA6AF0 { __forceinline Tag_140FA6AF0() = default; };','template<typename T> struct TagOf { explicit __forceinline TagOf() {} };\ntypedef TagOf<int> Tag_140FA6AF0;','enum class Tag_140FA6AF0 : char { eNone };',
     'struct None_140FA6AF0 {};\nstruct Tag_140FA6AF0 : None_140FA6AF0 { __forceinline Tag_140FA6AF0() {} };','struct __declspec(empty_bases) Tag_140FA6AF0 {};']
    U=['Tag_140FA6AF0()','Get_140FA6AF0()','Tag_140FA6AF0{}','Id_140FA6AF0(Tag_140FA6AF0())']
    F='''__forceinline Tag_140FA6AF0 Get_140FA6AF0() { return Tag_140FA6AF0(); }
__forceinline Tag_140FA6AF0 Id_140FA6AF0(Tag_140FA6AF0 t) { return t; }
'''
    for (gi,g),(ui,u) in itertools.product(enumerate(G),enumerate(U)):
        yield '%d%d'%(gi,ui),S.replace(D,g+'\n'+F).replace('Tag_140FA6AF0(), &tOptions',u+', &tOptions')
