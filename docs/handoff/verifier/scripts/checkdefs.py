# Table callees with no verified definition when last looked (nodef.json): print those that have one now, with the entry, so it can be compared. --init rewrites the list.
import json, os, sys
root = sys.argv[1]; os.chdir(root); P = '/mnt/project-files/d2r/verifier/nodef.json'
r = json.load(open('build/registry.json'))['functions']; t = json.load(open('build/ltcg_dropped_args.json'))['callees']
now = {k: v['dropped'] for k, v in t.items() if 'definition' not in ((r.get(k) or {}).get('source') or '') and not os.path.isdir('queue/matched/%X' % int(k, 16))}
if '--init' not in sys.argv:
    for k, d in json.load(open(P)).items():
        if k not in now and k in t: print('NOW VERIFIED', k, 'drops', d, '|', (r.get(k) or {}).get('name'), (r.get(k) or {}).get('proto'))
json.dump(now, open(P, 'w'), indent=0); print(len(now), 'table callees still without a verified definition')
