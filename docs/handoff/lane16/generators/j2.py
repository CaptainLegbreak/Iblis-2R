import itertools
S=open('/root/s/tx/140F227C0.cpp').read(); V='140F227C0'
D='struct Tag_140F227C0 {};'
def gen():
    G=[D,'struct Tag_140F227C0 { __forceinline Tag_140F227C0() {} };','struct Tag_140F227C0 { bool b; __forceinline Tag_140F227C0() {} };','struct Tag_140F227C0 { __forceinline Tag_140F227C0() = default; };','template<typename T> struct TagOf { explicit __forceinline TagOf() {} };\ntypedef TagOf<int> Tag_140F227C0;','enum class Tag_140F227C0 : char { eNone };',
     'struct None_140F227C0 {};\nstruct Tag_140F227C0 : None_140F227C0 { __forceinline Tag_140F227C0() {} };','struct __declspec(empty_bases) Tag_140F227C0 {};']
    U=['Tag_140F227C0()','Get_140F227C0()','Tag_140F227C0{}','Id_140F227C0(Tag_140F227C0())']
    F='''__forceinline Tag_140F227C0 Get_140F227C0() { return Tag_140F227C0(); }
__forceinline Tag_140F227C0 Id_140F227C0(Tag_140F227C0 t) { return t; }
'''
    for (gi,g),(ui,u) in itertools.product(enumerate(G),enumerate(U)):
        yield '%d%d'%(gi,ui),S.replace(D,g+'\n'+F).replace('Tag_140F227C0(), &tOptions',u+', &tOptions')
