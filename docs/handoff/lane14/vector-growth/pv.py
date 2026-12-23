import sys,subprocess
f_,V_=sys.argv[1:3]; Ps=sys.argv[3:] or ['nnn','ntn','nnt','ntt']; S_=open('/home/claude/s/'+f_).read()
for P_ in Ps:
    print('----',P_); sys.argv=['x',V_]; exec(S_.replace("tryp(v,*a,**k)","(pool if k.pop(\"entt\",0) else eback if k.pop(\"eb\",0) else grow)(v,*a,P=P_,**k)"))
    print('\n'.join(x[:100] for x in subprocess.run(['dd2',V_,'0'],capture_output=True,text=True).stdout.split('\n') if x[:1]=='*')[:900])
