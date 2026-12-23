import re,glob
Q=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/queue/matched/'
def proto(f):
    for p in glob.glob(Q+'*%X*/candidate.cpp'%f):
        t=open(p,errors='replace').read(); m=re.search(r'// 0x%016X\n(?:// iblis[^\n]*\n)?([^\n{]*sub_%016X\([^{;]*\))'%(f,f),t)
        if m:
            l=re.sub(r'\s+',' ',m.group(1)); l=re.sub(r'^(static |__declspec\(\w+\) |extern "C" )+','',l)
            a=l[l.index('(')+1:l.rindex(')')]; P=[]
            for x in [y.strip() for y in a.split(',') if y.strip() and y.strip()!='void']: P.append(re.sub(r'(?<=[\w*& ])\b\w+$','',x).strip() if re.search(r'[*& ]\w+$',x) else x)
            st=set(re.findall(r'\b([A-Z]\w+)\b(?=\s*[*&])',' '.join(P)+' '+l[:l.index('sub_')]))
            return ''.join('struct %s;\n'%x for x in sorted(st))+l[:l.index('(')]+'('+', '.join(P)+')'
    return None
if __name__=='__main__':
    import sys
    for a in sys.argv[1:]: print(a,'|',proto(int(a,16)))
