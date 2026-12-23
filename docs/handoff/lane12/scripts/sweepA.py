import sys,os,re,json,subprocess,glob,multiprocessing as mp
R='/home/claude/iblis-2r'; os.chdir(R); os.environ['IBLIS_CHAT']='2r-l12x'; os.environ.pop('TMPDIR',None)
H=open('Source/Include/D2R/Allocator.h').read().replace('#pragma once\n','').replace('extern IAllocator* g_pAllocator; ','static IAllocator* g_pAllocator; ')
H=H.replace('extern "C" int __cdecl _purecall();   // 0x000000014156F44C','extern "C" int __cdecl _purecall();   // 0x000000014156F44C\n// iblis: differs the compiler declares it this way itself')
H='// non-original: D2R/Allocator.h copied here with g_pAllocator of internal linkage, which tells the compiler what\n// link-time code generation knew: that no pointer reaches it.\n'+H.replace('inline IAllocator* GetAllocator','inline IAllocator* GetAllocator')
def job(v):
    s=open(f'queue/attempted/{v}/best.cpp').read()
    if 'D2R/Allocator.h' in s: t=re.sub(r'#include [<"]D2R/Allocator.h[>"][^\n]*\n',lambda m:H,s)
    else: t=re.sub(r'^extern (\w+\s*\*\s*g_\w+;\s*//\s*0x0*141F2E780)',r'static \1',s,flags=re.M|re.I)
    if s==t: return v,'nochange'
    os.makedirs(f'work/{v}',exist_ok=True); open(f'work/{v}/candidate.cpp','w').write(t)
    r=subprocess.run(['timeout','100','python3','tools/match.py','0x'+v,'--scratch'],capture_output=True,text=True)
    o=[l for l in r.stdout.split('\n') if l.strip() and 'bodies' not in l and 'scratch' not in l]
    return v,' '.join(o[:2])[:200]
if __name__=='__main__':
    op={x[0][7+0:]:x for x in json.load(open('/root/open.json'))}
    vs=[]
    for p in glob.glob('queue/attempted/*/best.cpp'):
        v=p.split('/')[2]; k='0x%016X'%int(v,16)
        if k[7:] not in op or os.path.exists(f'queue/claimed/{v}.json') or os.path.exists(f'queue/submitted/{v}') : continue
        s=open(p).read()
        if 'D2R/Allocator.h' in s or re.search('0x0*141F2E780',s,re.I): vs.append(v)
    print(len(vs),flush=True)
    with mp.Pool(4) as p:
        for v,r in p.imap_unordered(job,vs): print(v,r,flush=True)
