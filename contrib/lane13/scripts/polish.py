# polish.py VA : permok.cpp -> ok.cpp : names for temporaries, layout of touched lines
import sys,re,difflib,os
R='/home/claude/iblis-2r'
def fix(base,s):
    names=[]; 
    for m in re.finditer(r'\bt\d+_\d+\b',s):
        if m[0] not in names: names.append(m[0])
    for i,n in enumerate(names): s=re.sub(r'\b%s\b'%n,'value%s'%('' if len(names)==1 else i+1) if not re.search(r'\bvalue%s\b'%('' if len(names)==1 else i+1),s) else 'local%d'%(i+1),s)
    a=base.splitlines(); b=s.splitlines(); out=[]
    for op,i,j,k,l in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if op=='equal': out+=[(x,0) for x in b[k:l]]
        else:
            for x in b[k:l]:
                if '//' in x or '#' in x or '"' in x or x.strip().startswith('for') or 'struct' in x : out.append((x,0 if x.strip().startswith('//') else 1)); continue
                y=re.sub(r'\{ (?=\S)','{\n',x); y=re.sub(r'(?<=[;}]) \}','\n}',y); y=re.sub(r'\} else','}\nelse',y); y=re.sub(r'(?<=;) (?=[A-Za-z_*!(].*;)','\n',y); y=re.sub(r'(?<=\S) \{\n','\n{\n',y)
                out+=[(z,1) for z in y.split('\n')]
    # re-indent function bodies holding touched lines
    lines=[x for x,_ in out]; T=[t for _,t in out]; depth=0; start=None; res=list(lines); i=0
    n=len(lines); skip=0
    for i,x in enumerate(lines):
        if i<skip: continue
        pv=lines[i-1].strip() if i else ''
        if x.strip()=='{' and not re.match(r'(struct|class|union|namespace|enum|extern)\b',pv):
            ind=len(x)-len(x.lstrip()); 
            # find the end
            d=0; e=None
            for j in range(i,n):
                y=re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//.*','',lines[j]); d+=y.count('{')-y.count('}')
                if d==0: e=j; break
            if e is None: continue
            if not any(T[i:e+1]): skip=e; continue
            skip=e+1
            d=0; pend=0
            for j in range(i,e+1):
                y=re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//.*','',lines[j]).strip(); raw=lines[j].strip()
                if not raw: res[j]=''; continue
                if raw.startswith('#'): continue
                lvl=d-(1 if y.startswith('}') else 0)
                extra=1 if pend and not y.startswith('{') else 0
                label=1 if re.match(r'(case .*|default):',y) else 0
                res[j]=' '*(ind+4*(lvl+extra))+raw
                d+=y.count('{')-y.count('}')
                if re.match(r'(if|for|while|else)\b',y) and not y.endswith((';','{','}')): pend=1
                elif y.endswith(('&&','||',',','(','=','+','?')) : pend=pend or 1
                else: pend=0
    return '\n'.join(res)+'\n'
if __name__=='__main__':
    for v in sys.argv[1:]:
        p=f'{R}/work/{v}/'; b=f'{R}/queue/attempted/{v}/best.cpp'; b=b if os.path.exists(b) else p+'n0.cpp'
        open(p+'ok.cpp','w').write(fix(open(b,errors='replace').read().replace('\r',''),open(p+'permok.cpp').read().replace('\r','')))
