#!/usr/bin/env python3
"""DIAGNOSTIC, never a judge: how the retail build's own mode (/GL, /LTCG, profile-guided) compiles a candidate.

  python tools/pgodiag.py SRC.cpp VA             the function marked VA, never run in training
  python tools/pgodiag.py SRC.cpp NAME N         a `void NAME()` run N times in training
  LTCGONLY=1 python tools/pgodiag.py ...         /GL + /LTCG without a profile
  STALE=1 ...                                    the function changed after training

It compiles the source with /GL, links a small exe with stub callees of its own, runs the instrumented exe under wine for
the counts, links again with /USEPROFILE and prints the function's code. Use it when a difference looks like the
scheduler's; if it shows our order too, look at the source again. When it shows the image's, still look for a source
that gives it on its own: protobuf's AddDesc functions had one (docs/MATCHING_LESSONS.md). The profile build is confirmed for retail: only it puts a
thread-safe static's initialiser inline (`jle`), plain LTCG keeps it out of line (`jg`). Submissions are judged by
match.py only. Needs link.exe, pgort.lib and the CRT libraries of the toolset, and wine; about 15 seconds a run."""
import sys,os,subprocess,re,struct,shutil,glob; 
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import common, capstone
src,fn=sys.argv[1:3]; ANY=re.fullmatch(r'[0-9A-Fa-f]{9}',fn); calls=sys.argv[3] if len(sys.argv)>3 else '1'; D='/tmp/pgw'; shutil.rmtree(D,ignore_errors=True); os.makedirs(D)
V=settings()['cl'].split('/VC/Tools/')[0]; T=V+'/VC/Tools/MSVC/'+settings()['cl'].split('/MSVC/')[1].split('/')[0]; B=T+'/bin/HostX64/x64'; K=V+'/Windows Kits/10/Lib/10.0.19041.0'
open(D+'/x.cpp','w').write(open(src).read()+'\nint g_train; __declspec(noinline) int train(int n) { for (int i = 0; i < n; i++) g_train += i ^ n; return g_train; }\n')   # so that a profile exists even when FUNC never runs
real=open(D+'/x.cpp').read()
if os.environ.get('STALE'):   # the function changed after training: train with another body, then build the real one
    if os.environ['STALE']=='new': open(D+'/x.cpp','w').write(real[:real.index('// 0x%016X'%int(fn.split('_')[-1],16))]+'void %s() {}\n'%fn+real[real.index('\nint g_train;'):])   # an empty body in training
    else:
        k=real.index('{',real.index(' %s('%fn)); open(D+'/x.cpp','w').write('int g_train0;\n'+real[:k+1]+' if (g_train0 == 77) { g_train0 = 5; return; } '+real[k+1:])
print('cl',common.run_cl([D+'/x.cpp'],D+'/x.obj',['/GL']+sys.argv[4:])[0])
MANG='?%s@@YAXXZ'%fn
if ANY:
    tt=open(src).read(); m=re.search(r'// 0x0*%s\s*\n([^\n]*)'%fn,tt,re.I); nm=re.search(r'([~\w]+(?:::[~\w]+)*(?:operator[^(]*)?)\s*\(',m.group(1)).group(1).split('::')
    ok,out=common.compile_unit(D+'/x.cpp',D+'/x.obj'); o=Obj(D+'/x.obj') if ok else sys.exit(out)
    want=(('??1' if nm[-1][0]=='~' else '??0' if len(nm)>1 and nm[-1]==nm[-2] else '?')+(nm[-1].lstrip('~') if nm[-1][0]=='~' or (len(nm)>1 and nm[-1]==nm[-2]) else '@'.join(nm[::-1])))
    c=[q['name'] for q in o.symbols.values() if q['type']==0x20 and q['sec']>0 and q['name'].startswith(want+'@')]; MANG=c[0]; print('symbol',c)
    common.run_cl([D+'/x.cpp'],D+'/x.obj',['/GL']+sys.argv[4:])
s=settings(); p=lambda x:'Z:'+x.replace('/','\\')
env={'HOME':os.path.expanduser('~'),'PATH':'/usr/bin:/bin','WINEDEBUG':'-all','WINEPREFIX':s.get('wineprefix',os.path.expanduser('~/.wine')),'WINEPATH':p(B)}
W=s.get('wine','wine')
def run(a,out):
    r=subprocess.run([W]+a,env=env,cwd=D,stdout=open(out,'w'),stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=80); return r.returncode,open(out,errors='replace').read()
libs=[p(x) for x in (T+'/lib/x64/libcmt.lib',T+'/lib/x64/libvcruntime.lib',K+'/ucrt/x64/libucrt.lib',K+'/um/x64/kernel32.Lib')]
def link(*x):
    c,o=run([B+'/link.exe','/nologo','/FORCE:UNRESOLVED','/SUBSYSTEM:CONSOLE','/NODEFAULTLIB','/OPT:NOREF','/INCLUDE:'+MANG,'/INCREMENTAL:NO','/MACHINE:X64','/OUT:'+p(D+'/x.exe'),'/MAP:'+p(D+'/x.map')]+list(x)+[p(D+'/x.obj'),p(D+'/s.obj')]+libs,D+'/link.out'); return c,o
def stubs(alts):
    t='extern "C" { __declspec(align(64)) char zbuf[4096]; char one[64]={1,1,1,1}; void* fstub(); void* tbl[64]={%s}; void* obuf[8192]={tbl}; void* palloc[2]={obuf,obuf}; void* fstub(){ obuf[0]=tbl; return obuf; } }\nint train(int);\nint main(){ train(500000); %s return 0; }\n'%(','.join(['(void*)fstub']*64),'' if ANY else 'void %s(); for(int i=0;i<%s;i++) %s();'%(fn,calls,fn))
    for y,to in alts: t+='#pragma comment(linker,"/alternatename:%s=%s")\n'%(y,to)
    open(D+'/s.cpp','w').write(t); c,o=common.run_cl([D+'/s.cpp'],D+'/s.obj',[]); assert not c,o
stubs([]); c,o=link('/LTCG')
un=sorted({m.group(1) for m in re.finditer(r'unresolved external symbol .*?\((\S+)\)(?: referenced|\s*$)',o,re.M)}|{m.group(1) for m in re.finditer(r'unresolved external symbol ([A-Za-z_]\w*)(?: referenced|\s*$)',o,re.M)})
A=[]
for y in un:
    if y.startswith('__imp_'): continue
    data=re.search(r'@@3',y) or y.startswith('??_7')
    A.append((y,'one' if 'DEAADA' in y else 'palloc' if 'g_pAllocator' in y or '141F2E780' in y or '141D0CF58' in y else 'zbuf' if data else 'fstub'))
stubs(A); print(len(A),'stubs')
if os.environ.get('LTCGONLY'):
    c,o=link('/LTCG'); print('ltcg only',c)
else:
    c,o=link('/LTCG','/GENPROFILE:PGD='+p(D+'/x.pgd'),p(T+'/lib/x64/pgort.lib')); print('gen',c,[l for l in o.split('\n') if 'error' in l][:4])
    r=run([D+'/x.exe'],D+'/run.out'); print('run',r[0],r[1][:200]); print([os.path.basename(f) for f in glob.glob(D+'/*.pgc')])
    if os.environ.get('STALE'):
        open(D+'/x.cpp','w').write(real); print('cl',common.run_cl([D+'/x.cpp'],D+'/x.obj',['/GL']+sys.argv[4:])[0])
    c,o=link('/LTCG','/USEPROFILE:PGD='+p(D+'/x.pgd')); print('use',c,o[-900:])
m=re.search(re.escape(MANG)+r'\s+([0-9a-f]{16})',open(D+'/x.map',errors='replace').read()); va=int(m.group(1),16)
d=open(D+'/x.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; base=struct.unpack_from('<Q',d,pe+48)[0]
for i in range(n):
    vs,vr,rs,ro=struct.unpack_from('<IIII',d,so+40*i+8)
    if vr<=va-base<vr+vs: off=ro+va-base-vr
for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(d[off:off+3000],0):
    print(hex(i.address),i.mnemonic,re.sub(r'rip [+-] 0x\w+','rip',i.op_str))
    if i.mnemonic in('ret','int3'): break
