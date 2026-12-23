import sys; W=sys.argv[1:]; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from full3 import *
import io,contextlib
RN=lambda c:[re.sub(r'\b(r(si|di|bx|bp|1[2-5])|e(si|di|bx|bp)|r1[2-5]d)\b','R',re.sub(r'\[(rsp|rbp|r11)[^\]]*\]','[S]',x)) for x in c]
for v in W:
    V=int(v,16)
    try:
        f=io.StringIO()
        with contextlib.redirect_stdout(f): b=builder(V); s=[]
        for b.al in (0,1): s+=[(n+' al%d'%b.al,t) for n,t in vs(b,((),('-e',))) if 'cur' in n or 'ter r7' in n and 'f0' in n][:3]
        O=mass.orig(V); os_=[]
        import os; os.makedirs('work/'+v,exist_ok=True)
        for n,t in s:
            try: c=mass.code(V,[t])[0]; os_.append((mass.diff(O,c),mass.diff(RN(O),RN(c)),n)); open('work/%s/d_%s.cpp'%(v,n.replace(' ','_')),'w').write(t); 
            except SystemExit as e: err=[l for l in str(e).split('\n') if 'error' in l][:2]; os_.append((99999,0,n,err)); open('work/%s/err.cpp'%v,'w').write(t)
        os_.sort(key=lambda x:x[:2]); print(v,len(O),os_[0], f.getvalue()[:200].replace('\n',' '))
        if os_[0][0]<99999: open('work/%s/draft.cpp'%v,'w').write(open('work/%s/d_%s.cpp'%(v,os_[0][2].replace(' ','_'))).read())
    except Exception as e:
        import traceback; print(v,'ERR',traceback.format_exc()[-300:].replace('\n',' | '))
