import where
import sys; from gen_ad import *
def er0(va,E,src):
    t=growth(va,E,src)
    t=t.replace('template %s* std::vector<%s>::_Emplace_reallocate<%s>(%s* const pWhere, %s&& tValue);'%(E,E,E,E,E),'template %s* std::vector<%s>::_Emplace_reallocate<>(%s* const pWhere);'%(E,E,E))
    return t.replace('puts the new element in place.','makes the new element in place.')
E='Element_14053B9D0'
src='''struct %s
{
    float fField00 = 1.0f;           // 0x00
    float fField04 = 1.0f;           // 0x04
    float fField08 = 1.0f;           // 0x08
    float fField0C = 0.0f;           // 0x0C
    float fField10 = 1.0f;           // 0x10
    float fField14 = 0.0f;           // 0x14
    <<<float fField18 = 0.0f;           // 0x18|||int nField18 = 0;                // 0x18>>>
    float fField1C = 1.0f;           // 0x1C
    float fField20 = 0.0f;           // 0x20
    <<<float fField24 = 0.0f;           // 0x24|||int nField24 = 0;                // 0x24>>>
    bool bField28 = false;           // 0x28
};

'''%E
open('r3B9D0.txt','w').write(er0(0x14053B9D0,E,src))
E='Element_1401B3D10'
t=growth(0x1401B3D10,E,'''struct %s
{
    unsigned long long nFirst = 0;   // 0x00
    unsigned long long nSecond = 0;  // 0x08
};

'''%E)
a=t.index('// 0x00000001401B3D10'); t=t[:a]
from gen_eb import *
p=P; i=p.index('// The library\'s own body'); j=p.index('template decltype(auto)')
body=p[i:j].replace('Component_14089DB40',E)
t=t[:t.index('// Inlined at both')]+'template<> [[noreturn]] void std::vector<%s>::_Xlength();   // 0x00000001401B4B70\n// iblis: differs the standard library\'s own name for it\n\n'%E+CA.replace('{E}',E)+'\n'+body+'''template
// 0x00000001401B3D10
<<<std::vector<{E}>::iterator std::vector<{E}>::emplace<{E}>(std::vector<{E}>::const_iterator tWhere, {E}&& tValue);|||std::vector<{E}>::iterator std::vector<{E}>::insert(std::vector<{E}>::const_iterator tWhere, {E}&& tValue);>>>
'''.replace('{E}',E)
t=t.replace("_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.","emplace, with the game's allocator: puts an element before the given place.")
open('i3D10.txt','w').write(t)
