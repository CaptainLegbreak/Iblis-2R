# crp.py FILE VA : const-reference search over every choice of the unused arguments, body written out
import sys,subprocess,os,io,contextlib
f_,V_=sys.argv[1:3]; S_=open('/home/claude/s/'+f_).read(); bases=[]; seen_=set()
for P_ in (sys.argv[3:] or ['nnn','ntn','nnt','tnn','ttn']):
  for C_ in ('inline','loop'):
    sys.argv=['x',V_]
    with contextlib.redirect_stdout(io.StringIO()):
        exec(S_.replace("tryp(v,*a,**k)","(k.update(copyr=C_) if k.get('copyr')=='inline' else None, (pool if k.pop('entt',0) else eback if k.pop('eb',0) else grow)(v,*a,P=P_,**k))"))
        if '__forceinline ' + 'X' and '_Emplace_reallocate<' in (zz_:=open(f'/home/claude/iblis-2r/work/{V_}/candidate.cpp').read()) and re.search(r'\ntemplate \w+\* std::vector', zz_): spell(V_)
    x_=open(f'/home/claude/iblis-2r/work/{V_}/candidate.cpp').read()
    if x_ in seen_: continue
    seen_.add(x_); q_=f'/home/claude/v/crp_{V_}_{P_}{C_[0]}.cpp'; open(q_,'w').write(x_); bases.append(q_)
print([os.path.basename(b).split('_')[-1] for b in bases]); print(subprocess.run(['cr',V_]+bases,capture_output=True,text=True,env=dict(os.environ,LIM=os.environ.get('LIM','85'))).stdout[:500])
