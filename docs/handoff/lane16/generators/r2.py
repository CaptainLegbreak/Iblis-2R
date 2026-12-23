import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import r1
A=open('/home/claude/iblis-2r/queue/matched/14061D0E0/candidate.cpp').read()
A=A[A.index('// Assigns a new shared object'):].replace('\nvoid sub_','\n__declspec(noinline) void sub_').replace('_InterlockedIncrement(&pShared->nRefs);','pShared->AddRef();').replace('_InterlockedExchangeAdd(&pOld->nRefs, -1) == 1','(*(std::atomic<int>*)&pOld->nRefs)-- == 1')
S9=open('/home/claude/iblis-2r/queue/matched/1407E4900/candidate.cpp').read()
S9=S9[S9.index('typedef union'):].replace('\nString_1407E4900* sub_00000001407E4900(','\n__declspec(noinline) String_1407E4900* sub_00000001407E4900(')
def gen(V='1407FEB70',T=None,G=None):
    for k,s in (G or r1.gen()):
        if k[1]=='1' and 0: continue
        a=re.search(r'void sub_000000014061D0E0\(SharedRef[^\n]*\n',s)
        p=s.replace(a.group(0),A)
        if G is None: yield k+'p',p
        b=re.search(r'struct String_1407E4900;\nString_1407E4900\* sub_0+1407E4900[^\n]*\n',p)
        yield k+'pq',p.replace(b.group(0),S9)
        yield k+'pn',p.replace(b.group(0),b.group(0).replace('\nString','\n__declspec(noalias) String'))
        yield k+'n',s.replace(b.group(0),b.group(0).replace('\nString','\n__declspec(noalias) String')).replace(a.group(0),'__declspec(noalias) '+a.group(0))
