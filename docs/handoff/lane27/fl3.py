# Flush functions of PopcornFX sampler sinks
W='/home/claude/iblis-2r/work/'
import os
def gen(va,N,ty='float',avg=True,weight=True,form=1,post=None):
    A='1410335F0'
    s=open('/home/claude/gen/flush2.cpp').read()
    s=s.replace('nGeneration','nType').replace("the curve's cached evaluator when it is of\n// the current generation, else a new one; zero when there is none or it fails)","the shape's cached evaluator when it is of\n// the right type, else its default one; zero when there is none or it fails)")
    s=s.replace('Curve_','Shape_').replace('pTheCurve','pTheShape').replace('pCurve','pShape')
    # layout
    o=8; L='    char unk0x00[0x8];\n'
    def f(d,n,sz):
        nonlocal o,L
        L+=f'    {d+" "+n+";":<40}// 0x{o:02X}\n'; o+=sz
    f(f'Vec_{A}','tSum',4*N)
    if avg: f(f'Vec_{A}','tAverage',4*N)
    if weight: f('float','fWeight',4)
    f('unsigned int','nCount',4)
    if o%8: o0=o; L+=f'    char unk0x{o0:02X}[0x4];\n'; o+=4
    if True: L+=f'    char unk0x{o:02X}[0x8];\n'; o+=8
    f(f'Shape_{A}*','pShape',8); f(f'Owner_{A}*','pOwner',8)
    L+=f'    char unk0x{o:02X}[0x10];\n'; o+=16
    f(f'Vec_{A}*','pValues',8); f('float*','pDistances',8); f('unsigned int','nPending',4); f('unsigned int','nKey',4)
    i=s.index(f'struct Sink_{A}\n{{\n'); j=s.index('    void Flush',i)
    s=s[:i]+f'struct Sink_{A}\n{{\n'+L+'\n'+s[j:]
    s=s.replace('// A value of 2 floats',f'// A value of {N} {ty}s').replace('    float aValues[2];',f'    {ty} aValues[{N}];').replace('j < 2','j < '+str(N))
    if N==1: s=s.replace('1 floats; its arithmetic runs over the components','one float, written as an array like its wider siblings').replace('1 ints; its arithmetic runs over the components','one int, written as an array like its wider siblings')
    if ty=='int': s=s.replace('tTheSum.aValues[j] += pValue->aValues[j] * f;','tTheSum.aValues[j] += (int)((float)pValue->aValues[j] * f);')
    if not weight:
        s=s.replace('    float fTheWeight = fWeight;\n','').replace('            fTheWeight += f;\n','').replace('    fWeight = fTheWeight;\n','').replace('adds the weighted values and the\n// weights to the running sums.','adds the weighted values to the\n// running sum.')
    if form==1: s=ops(s,N,ty)
    if post: s=post(s)
    s=s.replace('Evaluator_'+A,'Entry')
    return s.replace(A,va)
CONV=True
CO='''        Vec_1410335F0 t;
        for (unsigned int j = 0; j < NN; ++j)
            t.aValues[j] = (int)((float)aValues[j] * f);
'''
CN='''        float aScaled[NN];
        for (unsigned int j = 0; j < NN; ++j)
            aScaled[j] = (float)aValues[j] * f;
        Vec_1410335F0 t;
        for (unsigned int j = 0; j < NN; ++j)
            t.aValues[j] = (int)aScaled[j];
'''
def ops(s,N,ty):
    A='1410335F0'
    m='(int)((float)aValues[j] * f)' if ty=='int' else 'aValues[j] * f'
    s=s.replace(f'    {ty} aValues[{N}];',f'''    {ty} aValues[{N}];

    Vec_{A} operator*(float f) const
    {{
        Vec_{A} t;
        for (unsigned int j = 0; j < {N}; ++j)
            t.aValues[j] = {m};
        return t;
    }}
    Vec_{A}& operator+=(const Vec_{A}& t)
    {{
        for (unsigned int j = 0; j < {N}; ++j)
            aValues[j] += t.aValues[j];
        return *this;
    }}''')
    if ty=="int" and CONV:
        s=s.replace(CO.replace('NN',str(N)),CN.replace('NN',str(N)))
    i=s.index('            for (unsigned int j = 0; j < '+str(N)+'; ++j)\n                tTheSum'); j=s.index('            fTheWeight') if '            fTheWeight' in s else s.index('            ++pValue')
    return s[:i]+'            tTheSum += *pValue * f;\n'+s[j:]
J=[('141033770',1,{}),('1410335F0',2,{}),('141033420',3,{}),('1410226A0',3,dict(avg=False,weight=False)),('141032F50',2,dict(ty='int')),('141032D90',3,dict(ty='int')),('141033100',1,dict(ty='int',form=1)),('141032BD0',4,dict(ty='int')),('141033270',4,{})]
if __name__=='__main__':
    for va,N,k in J:
        os.makedirs(W+va,exist_ok=True); open(W+va+'/fl.cpp','w').write(gen(va,N,**k)); print(va)
