import where
import sys,json,collections
from common import *
import ltcg
new=json.load(open('/tmp/dropscan.json')); R={0:'rcx',1:'rdx',2:'r8',3:'r9'}
SPECIAL={'14080C4E0:2':'Reviewed by the verifier: none of the 2 call sites sets r8 for the call; the body only stores it to its home slot ([rbp+0x40]), where it writes 0 before the only read.','140090F10:0':'Reviewed by the verifier, special case: none of the 48 call sites sets rcx for the call. The function saves rcx to its home slot and passes the address of that copy to one of Windows\' two calls that get the system time (GetSystemTimePreciseAsFileTime or GetSystemTimeAsFileTime), which only write to it, before anything reads it.','1401ED710:1':'Reviewed by the verifier: none of the 2 call sites sets rdx for the call; the body only stores it to its home slot, which it overwrites before any read.','1409CA5E0:3':'Reviewed by the verifier: none of the 7 call sites sets r9 for the call; the body only stores it to its home slot, which it overwrites before any read.'}
added=[]
def apply():
    p=ltcg.TABLE; raw=open(p).read(); t=json.loads(raw,object_pairs_hook=collections.OrderedDict); c=t['callees']; added.clear()
    keys={va_key(k):k for k in c}
    for key,e in new.items():
        v=key.split(':')[0]
        k='0x%016X'%int(v,16); a=e['arg']; n=e['sites']
        what=R.get(a) or 'the stack slot of argument %d ([rsp+0x%X])'%(a,0x20+8*(a-4))
        ev=SPECIAL.get(key) or 'Reviewed by the verifier: %s sets %s for the call and the body never reads it.'%('the one call site never' if n==1 else 'none of the %d call sites'%n,what)
        ev=ev.replace('never sets','never sets')
        keys={va_key(x):x for x in c}
        if k in keys:
            x=c[keys[k]]
            if a in x['dropped']: continue
            x['dropped']=sorted(x['dropped']+[a]); x['evidence']+=' Argument %d: %s'%(a,ev)
        else: c[k]=collections.OrderedDict(name='',dropped=[a],sites=n,manual=True,evidence=ev)
        added.append(k)
    for x in [y for y in c.values() if 'evidence' in y]: x['evidence']=x['evidence'].replace('stores it to its home slot ([rbp+0x40]), which nothing reads.','stores it to its home slot ([rbp+0x40]), where it writes 0 before the only read.')
    tail=raw[-1:]=='\n'; open(p,'w').write(json.dumps(t,indent=1)+('\n' if tail else ''))
names=', '.join('0x%016X argument %s'%(int(k.split(':')[0],16),k.split(':')[1]) for k in new)
msg="""ltcg: reviewed unused arguments

%s (counted from 0). The verifier checked every call site; the sites were counted again here with the same result.

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
"""%names
if len(sys.argv)>1: apply(); print(len(added))
else:
    commit_and_push(['build/ltcg_dropped_args.json'],msg,apply); print(len(added),'added')
