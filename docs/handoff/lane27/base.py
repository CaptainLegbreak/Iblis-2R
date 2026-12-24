# helpers the c*.py generators load: rd(v) recorded source, out(v, text, name) into work/, S(text, (old, new), ...)
exec(open('docs/handoff/lane27/b25.py').read().split("for v in ('1413529D0'")[0])
W='/home/claude/iblis-2r/work/'
def L(v,f='a'): return open(W+v+'/'+f+'.cpp').read()
def S(s,*r):
    for a,b in r:
        assert a in s,a; s=s.replace(a,b)
    return s
