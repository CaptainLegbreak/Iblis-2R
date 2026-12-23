from grid import *
C={'p':'    Vector4_1410318D0() {}\n    Vector4_1410318D0(float fX, float fY) : x(fX), y(fY) {}\n','q':'    Vector4_1410318D0() {}\n','r':'    ~Vector4_1410318D0() {}\n','s':'    Vector4_1410318D0(float fX, float fY) : x(fX), y(fY) {}\n'}
call='pSink->Add(pSink->pSource->GetStream<Vector4_1410318D0>(nStorage, pSink->tStream)[nElement], vDistance, nPending);'
def variants(v):
    o,f,d=(('Object_1410322D0','141032F50','1410322D0') if v=='1410310C0' else ('Object_141032520','1410335F0','141032520'))
    for k,c in C.items():
        n=0
        vec='struct Vector4_1410318D0\n{\n    float x;\n    float y;\n\n'+c+'};\n'
        for cp,rt,od in itertools.product((0,1),(0,1),(P+N+D,N+P+D)):
            for fl in (0,1):
                s=base(v,o,vec,ADD(cp,od,rt).replace('VEC','Vec_'+v),f,d)
                if v=='141030010': s=rep(s,'_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00())','_mm_and_ps(Mask3_14102AF00(), *pPoint)')
                if fl: s=rep(s,'// iblis: fp:fast\n','// iblis: fp:fast\n// iblis: std:c++17\n')
                w(v,f'w{k}{n:02d}',s); n+=1
for v in ('1410310C0','141030010'): variants(v)
