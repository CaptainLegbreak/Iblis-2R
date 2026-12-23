import sys; sys.argv=[sys.argv[0]]+sys.argv[1:]
import importlib.util,collections
s=importlib.util.spec_from_file_location('rc','/home/claude/scripts/recheck.py'); m=importlib.util.module_from_spec(s); s.loader.exec_module(m)
for v in sys.argv[2:]:
    v,r,old=m.one(v)
    print('##',v,r['status'],'recorded',old.get('verified'),old.get('chat'),'| extra now',sorted(set(r['functions_verified'])^set(old.get('functions_verified',[]))))
    for p in r['problems'][1:4]: print('   ',p[:260])
