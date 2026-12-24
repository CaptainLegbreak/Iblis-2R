from grid import *
C={'p':'    Vector4_140FAD600() {}\n    Vector4_140FAD600(float fX, float fY) : x(fX), y(fY) {}\n','q':'    Vector4_140FAD600() {}\n','r':'    ~Vector4_140FAD600() {}\n','s':'    Vector4_140FAD600(float fX, float fY) : x(fX), y(fY) {}\n'}
call='pSink->Add(pSink->pSource->GetStream<Vector4_140FAD600>(nStorage, pSink->tStream)[nElement], vDistance, nPending);'
def variants(v):
    o,f,d=(('Object_140FAE000','140FAEC80','140FAE000') if v=='140FACDF0' else ('Object_140FAE250','140FAF320','140FAE250'))
    for k,c in C.items():
        n=0
        vec='struct Vector4_140FAD600\n{\n    float x;\n    float y;\n\n'+c+'};\n'
        for cp,rt,od in itertools.product((0,1),(0,1),(P+N+D,N+P+D)):
            for fl in (0,1):
                s=base(v,o,vec,ADD(cp,od,rt).replace('VEC','Vec_'+v),f,d)
                if v=='140FABD40': s=rep(s,'_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_140FA6C30())','_mm_and_ps(Mask3_140FA6C30(), *pPoint)')
                if fl: s=rep(s,'// iblis: fp:fast\n','// iblis: fp:fast\n// iblis: std:c++17\n')
                w(v,f'w{k}{n:02d}',s); n+=1
for v in ('140FACDF0','140FABD40'): variants(v)
