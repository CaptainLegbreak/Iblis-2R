import sys,json; a=sys.argv[:]; sys.argv=['ms.py',a[1],'/dev/null','1','e0.py' if len(a)<5 else a[4]]
exec(open('/root/pcre/ms.py').read().split("if __name__=='__main__'")[0])
J=json.loads(a[2]); st=(tuple(J['modes'].items()),frozenset(J['na']),frozenset(J['rs'])); open(a[3],'w').write(src(st)); print(one(st))
