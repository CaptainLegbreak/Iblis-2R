from atom import w,W
import re,itertools
Q='/home/claude/iblis-2r/queue/matched/'
def rep(s,a,b,c=-1):
    assert a in s,a[:90]
    return s.replace(a,b,c)
def base(v,obj,vec,add,flush,done,off=0x10,aligned=False):
    s=open(Q+'140FAD600/candidate.cpp').read()
    s=rep(s,'''struct Vector4_140FAD600
{
    float a[4];
};
''',vec)
    s=s.replace('Vector4_140FAD600','Vec_'+v)
    i=s.index('struct Object_140FADE80\n'); j=s.index('    __forceinline void Add('); k=s.index('__forceinline unsigned int FloatBits_140FA6C30')
    o=lambda x:f'0x{x-off:02X}'
    st=f'''struct Object_140FADE80
{{
    float fRadiusSq;                        // 0x00
    float fScale;                           // 0x04
    char unk0x08[0x{0x28-off:X}];
    const Handles_140FAD600* pRefs;         // {o(0x30)}
    char unk0x38[0x10];
    const Storages_140FAD600* pSource;      // {o(0x48)}
    Index_140FAD600 tStream;                // {o(0x50)}
    char unk0x54[4];
    Vec_{v}* pPositions;              // {o(0x58)}
    float* pDistances;                      // {o(0x60)}
    unsigned int nPending;                  // {o(0x68)}

{add}}};
void sub_0000000{flush}(Object_140FADE80* pObject, int nPending);   // 0x0000000{flush}
void sub_0000000{done}(Object_140FADE80* pObject);   // 0x0000000{done}

'''
    s=s[:i]+st+s[k:]
    s=s.replace('140FAE900',flush).replace('sub_0000000140FADE80',f'sub_0000000{done}').replace('Object_140FADE80',obj)
    if aligned: s=rep(s,'_mm_loadu_ps((const float*)pPoint)','*pPoint')
    return s.replace('140FAD600',v)
ADD=lambda copy,order,root:f'''    __forceinline void Add(const VEC& tPosition, __m128 vDistanceSq, unsigned int& nPending)
    {{
        // The distance is worked out on splatted values; only the first lane is stored.
        const __m128 vFirst = _mm_load_ss(&fScale);
        const __m128 vScale = _mm_shuffle_ps(vFirst, vFirst, 0);
{'        const __m128 vRoot = _mm_sqrt_ss(_mm_shuffle_ps(vDistanceSq, vDistanceSq, 0));'+chr(10) if root else ''}{'        const VEC tCopy = tPosition;'+chr(10) if copy else ''}        const size_t n = nPending;
{order.replace('ROOT','vRoot' if root else '_mm_sqrt_ss(_mm_shuffle_ps(vDistanceSq, vDistanceSq, 0))').replace('SRC','tCopy' if copy else 'tPosition')}    }}
'''
P='        pPositions[n] = SRC;\n'; N='        nPending = (unsigned int)n + 1;\n'; D='        pDistances[n] = _mm_cvtss_f32(_mm_mul_ss(ROOT, _mm_shuffle_ps(_mm_set_ss(_mm_cvtss_f32(vScale)), _mm_set_ss(_mm_cvtss_f32(vScale)), 0)));\n'
V2='struct Vector4_140FAD600\n{\n    float x;\n    float y;\n};\n'
V2c='struct Vector4_140FAD600\n{\n    float x;\n    float y;\n\n    Vector4_140FAD600() {}\n    Vector4_140FAD600(const Vector4_140FAD600& t) : x(t.x), y(t.y) {}\n    Vector4_140FAD600& operator=(const Vector4_140FAD600& t) { x = t.x; y = t.y; return *this; }\n};\n'
if __name__=='__main__':
    n=0
    for cp,od,rt in itertools.product((0,1),(P+N+D,N+P+D,N+D.replace('pDist','pDist')+P),(0,1)):
        for v,o,vec,f,d in (('140FACDF0','Object_140FAE000',V2,'140FAEC80','140FAE000'),('140FABD40','Object_140FAE250',V2c,'140FAF320','140FAE250')):
            for al in (0,1):
                w(v,f'a{n:02d}{al}',base(v,o,vec,ADD(cp,od,rt).replace('VEC','Vec_'+v),f,d,aligned=al))
        n+=1
def variants(v):
    o,f,d=(('Object_140FAE000','140FAEC80','140FAE000') if v=='140FACDF0' else ('Object_140FAE250','140FAF320','140FAE250'))
    vecs={'a':'struct Vector4_140FAD600\n{\n    float a[2];\n};\n','l':'struct Vector4_140FAD600\n{\n    long long n;\n};\n','x':V2,'c':V2c,
     'd':'struct Vector4_140FAD600\n{\n    float a[2];\n\n    Vector4_140FAD600() {}\n    Vector4_140FAD600(const Vector4_140FAD600& t) { a[0] = t.a[0]; a[1] = t.a[1]; }\n    Vector4_140FAD600& operator=(const Vector4_140FAD600& t) { a[0] = t.a[0]; a[1] = t.a[1]; return *this; }\n};\n'}
    call='pSink->Add(pSink->pSource->GetStream<Vector4_140FAD600>(nStorage, pSink->tStream)[nElement], vDistance, nPending);'
    n=0
    for k,vec in vecs.items():
        for cp,rt,od in itertools.product((0,1),(0,1),(P+N+D,N+P+D)):
            for m in range(3):
                s=base(v,o,vec,ADD(cp,od,rt).replace('VEC','Vec_'+v),f,d,aligned=(v=='140FABD40'))
                c=call.replace('Vector4_140FAD600','Vec_'+v)
                if m==1: s=rep(s,c,f'const Vec_{v} tPosition = pSink->pSource->GetStream<Vec_{v}>(nStorage, pSink->tStream)[nElement];\n                            pSink->Add(tPosition, vDistance, nPending);')
                if m==2: s=rep(s,'inline T operator[](unsigned int nIndex) const { return *(const T*)','inline const T& operator[](unsigned int nIndex) const { return *(const T*)')
                w(v,f'v{k}{n:02d}',s); n+=1
if __name__=='__main__':
    for v in ('140FACDF0','140FABD40'): variants(v)
