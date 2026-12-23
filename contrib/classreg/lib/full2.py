from full import *
def vs(b,opts=((),('-e',))):
    for o in opts:
        try: s0=chain(b(o,0))
        except AssertionError as e: print('assert',e); continue
        for c in (0,1):
            for n,t in crv(nx(s0,0,c),fi=('__forceinline',)): yield ''.join(o)+'c%d '%c+n,t
if __name__=='__main__':
    for v in D._a[1:]:
        V=int(v,16); b=builder(V); R,L=run(V,list(vs(b)),'fu',top=5,show=900)
