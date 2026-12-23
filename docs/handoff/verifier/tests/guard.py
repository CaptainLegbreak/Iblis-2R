import sys,os,re; sys.path.insert(0,'/tmp/ob/tools'); os.chdir('/tmp/ob')
from multiprocessing import Pool
from common import *
import match
img=Image(settings()['image']); D='/mnt/project-files/d2r/lane14/static-maps/'
def run(a):
    v,w,t=a; d='/tmp/sa/G/%s_%d'%(v,abs(hash(w))%10**9); os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(t)
    try: r=match.run('0x'+v,d+'/candidate.cpp',img,log=False)
    except Exception as e: return v,w,'EXC '+repr(e)[:150],''
    return v,w,r['status'],next((x for x in r['problems'] if x),'')[:230]
def muts(v,s):
    G=re.search(r'extern int (g_\w+);\s*// (0x\w+)',s[s.index('namespace crt'):]); O=re.search(r'extern char (g_\w+)\[\];\s*// (0x\w+)',s[s.index('namespace crt'):]); g,o=G[1],O[1]
    B=re.search(r'extern void\* (g_\w+);\s*// (0x\w+)',s); dt=re.search(r'atexit\((sub_\w+)\)',s)[1]
    h=lambda x,d: '0x%016X'%(int(x,16)+d)
    def re_addr(t,n,a,d):   # the variable at another address, name and marker alike
        return t.replace(n,'g_%016X'%(int(a,16)+d)).replace('// '+a,'// '+h(a,d))
    i=s.index('if (%s > _Init'%g); A,Z=s[:i],s[i:]
    other='g_0000000141F7F000'
    decl='extern int %s;   // 0x0000000141F7F000\n'%other
    p=A.rindex('// The ') if '// The ' in A else A.rindex('extern'); A2=A[:p]+decl+A[p:]
    M=[('base',s),
     ('guard +4 everywhere',re_addr(s,g,G[2],4)),('guard -8 everywhere',re_addr(s,g,G[2],-8)),
     ('guard marker only +4',s.replace('extern int %s;   // %s'%(g,G[2]),'extern int %s;   // %s'%(g,h(G[2],4)))),
     ('object +8 everywhere',re_addr(s,o,O[2],8)),('object -0x10 everywhere',re_addr(s,o,O[2],-16)),
     ('object marker only +8',s.replace('extern char %s[];   // %s'%(o,O[2]),'extern char %s[];   // %s'%(o,h(O[2],8)))),
     ('object built 8 in: new (o + 8)',s.replace('new (%s)'%o,'new (%s + 8)'%o)),
     ('returns o + 8',re.sub(r'return ([^;]*%s[^;]*);'%o,lambda m:'return %s;'%m[1].replace(o,'(%s + 8)'%o),s)),
     ('returns the guard',re.sub(r'return ([^;]*%s[^;]*);'%o,lambda m:'return %s;'%m[1].replace(o,'&'+g),s)),
     ('guard and object mixed up: object built in the guard',s.replace('new (%s)'%o,'new (&%s)'%g)),
     ('guard and object swapped',s.replace('// '+G[2],'// @').replace('// '+O[2],'// '+G[2]).replace('// @','// '+O[2])),
     ('outer test on another guard',A2+Z.replace(g,other,1)),
     ('header on another guard',A2+Z.replace('_Init_thread_header(&%s)'%g,'_Init_thread_header(&%s)'%other)),
     ('inner test on another guard',A2+Z.replace('if (%s == -1)'%g,'if (%s == -1)'%other)),
     ('footer on another guard',A2+Z.replace('_Init_thread_footer(&%s)'%g,'_Init_thread_footer(&%s)'%other)),
     ('footer on the object',s.replace('_Init_thread_footer(&%s)'%g,'_Init_thread_footer((int*)%s)'%o)),
     ('header on the object',s.replace('crt::_Init_thread_header(&%s)'%g,'crt::_Init_thread_header((int*)%s)'%o)),
     ('header and footer calls swapped',s.replace('crt::_Init_thread_header(','crt::@(').replace('crt::_Init_thread_footer(','crt::_Init_thread_header(').replace('crt::@(','crt::_Init_thread_footer(')),
     ('header and footer addresses swapped',s.replace('0x000000014156E2CC','@').replace('0x000000014156E26C','0x000000014156E2CC').replace('@','0x000000014156E26C')),
     ('header address wrong',s.replace('0x000000014156E2CC','0x000000014156E2C8')),
     ('header named abort',s.replace('_Init_thread_header','_Init_thread_abort')),
     ('names swapped, addresses right',s.replace('_Init_thread_header','@').replace('_Init_thread_footer','_Init_thread_header').replace('@','_Init_thread_footer')),
     ('no footer',re.sub(r'\n[^\n]*crt::_Init_thread_footer\(&[^\n]*;','',s)),
     ('no atexit',s.replace('atexit(%s);'%dt,'')),
     ('atexit of another function',s.replace(dt,'sub_%016X'%(int(dt[4:],16)+0x40)).replace('// 0x'+dt[4:],'// 0x%016X'%(int(dt[4:],16)+0x40))),
     ('atexit address wrong',s.replace('0x000000014156E12C','0x000000014156E13C')),
     ('another thread variable by name',s.replace('_Init_thread_epoch','_Init_thread_era')),
     ('guard >= epoch',s.replace(' > _Init_thread_epoch',' >= _Init_thread_epoch')),
     ('guard < epoch',s.replace(' > _Init_thread_epoch',' < _Init_thread_epoch')),
     ('inner test == 0',s.replace('if (%s == -1)'%g,'if (%s == 0)'%g)),
     ('a member moved: size and factor',re.sub(r'(    unsigned long long nSize;[^\n]*\n)(    float fMaxLoadFactor;[^\n]*\n)',r'\2\1',s)),
    ]
    if B: M+=[('second name at another member',re_addr(s,B[1],B[2],8)),('second name for the guard',s.replace(B[1],'g_X').replace('extern void* g_X;   // %s'%B[2],'extern void* g_X;   // %s'%G[2]))]
    return [(v,w,t) for w,t in M if w=='base' or t!=s],[w for w,t in M if w!='base' and t==s]
if __name__=='__main__':
    if sys.argv[1]=='base': J=[(f[:-4],'base',open(D+f).read()) for f in sorted(os.listdir(D)) if re.match('1.*cpp$',f)]
    else:
        J=[]
        for v in sys.argv[2:]:
            m,u=muts(v,open(D+v+'.cpp').read()); J+=m; print(v,'not applicable:',u)
    import collections; c=collections.Counter()
    with Pool(8) as P:
        for v,w,s,p in P.imap(run,J):
            c[s]+=1
            if sys.argv[1]!='base' or s!='EQUAL': print(v,'%-46s'%w,s,p[:170])
    print(c)
