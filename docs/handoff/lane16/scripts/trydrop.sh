# trydrop.sh VA CALLEE16 "[4,5]" : local-only what-if with a dropped-args entry, table restored afterwards
. /root/env.sh
trap 'git checkout -q build/ltcg_dropped_args.json' EXIT
python3 - "$2" "$3" <<'P'
import json,sys
p='build/ltcg_dropped_args.json'; d=json.load(open(p)); k='0x%016X'%int(sys.argv[1],16)
e=d['callees'].setdefault(k,{'name':'','dropped':[],'sites':0,'set_counts':[]})
e['dropped']=sorted(set(e['dropped'])|set(json.loads(sys.argv[2]))); json.dump(d,open(p,'w'),indent=1)
P
t match $1 --scratch
