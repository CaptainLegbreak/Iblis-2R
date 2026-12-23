"""second template, from the solved 14102C9C0"""
import sys,re; sys.path.insert(0,'/home/claude/scripts')
from combo import *
W='/home/claude/iblis-2r/work/'
B0=open('/home/claude/exp/base_C9C0.cpp').read(); V0='14102C9C0'
def cut(s,a,b): i=s.index(a); return i,s.index(b,i)
VEC=lambda n,f='int':f'''struct Vec_VA
{{
    {f} a[{n}];

    Vec_VA& operator+=(const Vec_VA& t) {{ for (int i = 0; i < {n}; ++i) a[i] += t.a[i]; return *this; }}
}};
'''
LOOK='''                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_VA t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const View_VA<Vec_VA> tView = pSink->pSource->GetStream<Vec_VA>(nStorage, pSink->tStream);
'''
def build(va,vec,obj,fields,done,pre,post,inner,finish,extra='',keyed='ptr',pts='++i, ++pPoint'):
    s=B0.replace(V0,'VA')
    i,j=cut(s,'struct Vec_VA\n','// An index into'); s=s[:i]+vec+s[j:]
    i,j=cut(s,'struct Object_1410326D0\n','__forceinline unsigned int FloatBits_'); s=s[:i]+f'struct {obj}\n{{\n{fields}}};\n{done}\n'+extra+s[j:]
    i=s.index('nMask);\n                    if (nCell < 0)\n                        continue;\n')+len('nMask);\n                    if (nCell < 0)\n                        continue;\n')
    j=s.index('                }\n            }\n        }\n    }\n    sub_',i)
    s=s[:i]+'                    const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];\n'+pre+'''                    const __m128* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
'''+post+f'''                    for (unsigned int i = 0; i < nPoints; {pts})
                    {{
                        __m128 v = _mm_sub_ps(_mm_and_ps(Mask3_14102AF00(), *pPoint), vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
{inner}                    }}
{finish}'''+s[j:]
    s=s.replace('Object_1410326D0* pSink',obj+'* pSink')
    d=re.search(r'(sub_\w+)\(',done)
    s=s.replace('    sub_00000001410326D0(pSink);\n','    '+d[1]+'(pSink);\n' if d else '')
    return s.replace('VA',va)
def save(va,s,n='a'): os.makedirs(W+va,exist_ok=True); open(f'{W}{va}/{n}.cpp','w').write(s); return f'{W}{va}/{n}.cpp'
INT=lambda va,o,extra='':''
PTRCMP='''    const int* p = &a.x;
    const int* q = &b.x;
    for (unsigned int i = 0; i < 3; ++i, ++p, ++q)
    {
        if (*p != *q)
            return false;
    }
    return true;
'''
KEY=[[],[(PTRCMP,PTRCMP.replace('&a.x','&b.x',1).replace('q = &b.x','q = &a.x'))]]+[[(PTRCMP,f'''    for (unsigned int i = 0; i < 3; ++i)
    {{
        if ((&{l}.x)[i] != (&{r}.x)[i])
            return false;
    }}
    return true;
''')] for l,r in (('a','b'),('b','a'))]
