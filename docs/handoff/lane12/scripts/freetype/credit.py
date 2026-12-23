import sys,re,os; sys.path.insert(0,'/root/ftdl'); import slice as S
def notice(path):
    s=open(os.path.join(S.R,path),errors='replace').read()[:3000]
    m=re.search(r'\*\s+(Copyright [^\n]*?)\s*\*/((?:\n/\*[^\n]*\*/)*)',s)
    L=[m.group(1)]
    if L[0].endswith(' by'):
        for l in m.group(2).split('\n')[1:]:
            l=re.sub(r'^/\*\s*|\s*\*/$','',l).strip()
            if not l: break
            L.append(l)
    return ' '.join(L).rstrip('.')+'.'
def files(name,mod,txt):
    fs=[S.srcfile(name,mod)]
    for q in re.findall(r'^static [^\n]*?\b(\w+)\(',txt,re.M):
        if q.startswith(('sub_','g_')): continue
        c=S.origdef(q,mod) or S.origdef(q,S.BM)
        if c:
            p=c[0][1][len(S.R)+1:]
            if p not in fs: fs.append(p)
    return fs
def header(name,mod,txt):
    if S.V.startswith('tom'):
        fs=[os.path.basename(f) for f in files(name,mod,txt)]
        return '// %s from the published source of LibTomMath %s (%s).\n// It is LibTomMath\'s own code, not a reconstruction. LibTomMath is in the public domain.'%(name,S.V[3:],', '.join(fs))
    fs=files(name,mod,txt); by={}
    for f in fs: by.setdefault(notice(f),[]).append(f)
    h=['// %s from the published source of FreeType %s (%s),'%(name,S.V.rstrip('i'),', '.join(fs)),
       '// with its record types cut down to the fields used here. It is FreeType\'s own code, not a reconstruction.']
    h+=['// '+n for n in by]
    h+=['// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the',
        '// FreeType project license (NOTICE-FreeType.txt).']
    return '\n'.join(h)
def apply(p,name=None,mod=None):
    t=open(p).read(); m=re.match(r'// FreeType [\w.]+ \((\S+)\): (\w+)\.\n',t)
    if not m: return False
    f,nm=m.groups(); d=f.split('/')[1]; mod=mod or {'base':'ftbase','cid':'type1cid','winfonts':'winfnt','gzip':'ftgzip','cache':'ftcache','lzw':'ftlzw'}.get(d,d)
    open(p,"w").write(header(nm,mod,t)+'\n'+t[m.end():]); return True
if __name__=='__main__':
    for p in sys.argv[1:]: print(p.split('/')[-2],apply(p))
