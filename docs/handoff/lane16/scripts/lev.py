# lev.py file.cpp : generator of lever variants of a source (text forms, pure callee, C++17, release forms)
import re,itertools,os
S=open(os.environ['LEV']).read()
def null_else(s):
    # T x = nullptr; if (p) { ... } return x;   ->  null in an else
    return re.sub(r'(\n[ \t]*(?:const )?char\* (\w+)) = nullptr;(\n[ \t]*if \([^\n]*\)\n)([ \t]*)\{\n(.*?)\n\4\}\n',lambda m: m.group(1)+';'+m.group(3)+m.group(4)+'{\n'+m.group(5)+'\n'+m.group(4)+'}\n'+m.group(4)+'else\n'+m.group(4)+'    '+m.group(2)+' = nullptr;\n',s,flags=re.S)
def inner_q(s):
    return re.sub(r'\n([ \t]*)(x|pText) = ([^\n;]*aText|[^\n;]*aNear);\n([ \t]*if \([^\n]*\)\n[ \t]*)\2 = \*\(const char\* const\*\)\2;',lambda m:'\n%sconst char* q = %s;\n%sq = *(const char* const*)q;\n%s%s = q;'%(m.group(1),m.group(3),m.group(4),m.group(1),m.group(2)),s)
def bhas(s):
    return re.sub(r'\n([ \t]*)if \((\w+) && \*\2\)\n([ \t]*)(\w+) = 1;',r'\n\1const bool bHas = \2 && *\2;\n\1if (bHas)\n\3\4 = 1;',s)
def ihas(s):
    return re.sub(r'\n([ \t]*)return (\w+) && \*\2;',r'\n\1int nHas = 0;\n\1if (\2 && *\2)\n\1    nHas = 1;\n\1return nHas != 0;',s)
def pure(s): return s.replace('#pragma function(memcmp)\n','')
def std17(s): return s.replace('// iblis: std:c++17\n','') if 'std:c++17' in s else '// iblis: std:c++17\n'+s
def atom(s):
    s2=s.replace('long volatile nRefs; ','std::atomic<int> nRefs;').replace('volatile long nRefs; ','std::atomic<int> nRefs;')
    if s2==s: return s
    for p in(r'\(?\*\(std::atomic<int>\*\)&((?:\w+(?:->|\.))*nRefs)\)?',): s2=re.sub(p,r'\1',s2)
    s2=re.sub(r'_InterlockedExchangeAdd\(&((?:\w+(?:->|\.))*nRefs), -1\) == 1',r'\1-- == 1',s2); s2=re.sub(r'_InterlockedIncrement\(&((?:\w+(?:->|\.))*nRefs)\)',r'++\1',s2)
    return s2 if '#include <atomic>' in s2 else '#include <atomic>\n'+s2
def post(s): return re.sub(r'\+\+((?:\w+(?:->|\.))*nRefs);',r'\1++;',s)
OPS=[('n',null_else),('q',inner_q),('b',bhas),('i',ihas),('p',pure),('s',std17),('a',atom),('o',post)]
def gen():
    yield 'base',S
    for r in range(1,6):
        for c in itertools.combinations(OPS,r):
            t=S
            for k,f in c:
                u=f(t)
                if u==t: break
                t=u
            else: yield ''.join(k for k,_ in c),t
