from full2 import *
def go(V,second=(),opts=((),('-e',)),show=900,top=5,filt=('cur','ter r7','ter r1')):
    b=builder(V); b.second=list(second); L=[]
    for b.al in (0,1):
        for fr in (False,True):
            b.fr=fr; L+=[('al%d fr%d '%(b.al,fr)+n,t) for n,t in vs(b,opts) if any(f in n for f in filt)]
    return run(V,L,'fu',top=top,show=show)
if __name__=='__main__':
    for v in D._a[1:]: go(int(v,16))
