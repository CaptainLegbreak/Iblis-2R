"""The order MSVC 14.28 gives stack objects (docs/MATCHING_LESSONS.md, "The order of stack places").

order(objects) takes {name: (align, late, size, refs, created)}: align as it counts for the list (16 for large objects),
late 1 for temporaries with a destructor, refs the number of references in the final code. It returns the names from the
lowest place up.
"""


def stdsort(a, P, IM=32):
    """std::sort as the MSVC library does it; P(x, y) is "x before y"."""
    a=list(a)
    def sw(i,j): a[i],a[j]=a[j],a[i]
    def med3(f,m,l):
        if P(a[m],a[f]): sw(m,f)
        if P(a[l],a[m]):
            sw(l,m)
            if P(a[m],a[f]): sw(m,f)
    def guess(f,m,l):
        c=l-f
        if c>40:
            s=(c+1)>>3; t=s<<1
            med3(f,f+s,f+t); med3(m-s,m,m+s); med3(l-t,l-s,l); med3(f+s,m,l-s)
        else: med3(f,m,l)
    def part(F,L):
        m=F+((L-F)>>1); guess(F,m,L-1); pf=m; pl=pf+1
        while F<pf and not P(a[pf-1],a[pf]) and not P(a[pf],a[pf-1]): pf-=1
        while pl<L and not P(a[pl],a[pf]) and not P(a[pf],a[pl]): pl+=1
        gf=pl; gl=pf
        while 1:
            while gf<L:
                if P(a[pf],a[gf]): pass
                elif P(a[gf],a[pf]): break
                elif pl!=gf: sw(pl,gf); pl+=1
                else: pl+=1
                gf+=1
            while F<gl:
                p=gl-1
                if P(a[p],a[pf]): pass
                elif P(a[pf],a[p]): break
                else:
                    pf-=1
                    if pf!=p: sw(pf,p)
                gl-=1
            if gl==F and gf==L: return pf,pl
            if gl==F:
                if pl!=gf: sw(pf,pl)
                pl+=1; sw(pf,gf); pf+=1; gf+=1
            elif gf==L:
                gl-=1; pf-=1
                if gl!=pf: sw(gl,pf)
                pl-=1; sw(pf,pl)
            else:
                gl-=1; sw(gf,gl); gf+=1
    st=[(0,len(a))]
    while st:
        F,L=st.pop()
        if L-F<=IM:
            for i in range(F+1,L):
                v=a[i]
                if P(v,a[F]):
                    a[F+1:i+1]=a[F:i]; a[F]=v
                else:
                    j=i
                    while P(v,a[j-1]): a[j]=a[j-1]; j-=1
                    a[j]=v
            continue
        x,y=part(F,L); st.append((F,x)); st.append((y,L))
    return a


def order(objects):
    density = lambda n: objects[n][3] / objects[n][2]
    first = sorted(objects, key=lambda n: (objects[n][0], objects[n][2], -density(n), -objects[n][4] if objects[n][1] else objects[n][4]))
    key = lambda n: (objects[n][1], -density(n))
    return stdsort(first, lambda a, b: key(a) < key(b))
