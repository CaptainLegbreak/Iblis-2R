# Which commits recorded matches (moved a VA into queue/matched) since a date, by git author and time zone, and whether what they recorded breaks a rule we hold. Read only.
import json, subprocess, collections, sys, os
R = '/tmp/boardrepo'; os.chdir(R); since = sys.argv[1]
g = lambda *a: subprocess.run(['git'] + list(a), capture_output=True, text=True).stdout
ap = {k: set(v) for k, v in json.load(open('/home/claude/approved_args.json')).items()}; ref = {'0x0000000140F6BC30','0x00000001412E92D0'}
state = {r[0]: r[2] for r in json.load(open('build/functions.json'))['functions']}
out = collections.defaultdict(lambda: dict(commits=set(), vas=set(), chats=collections.Counter()))
cur = None
for l in g('log', 'origin/main', '--since=' + since, '--no-renames', '--diff-filter=A', '--name-only', '--format=@%h|%an|%aI|%s', '--', 'queue/matched').splitlines():
    if l.startswith('@'): cur = l[1:].split('|', 3)
    elif l.endswith('/result.json'):
        k = (cur[1], cur[2][-6:]); out[k]['commits'].add((cur[0], cur[2])); out[k]['vas'].add(l.split('/')[2])
for k, d in sorted(out.items(), key=lambda x: -len(x[1]['vas'])):
    bad = collections.defaultdict(list); chats = collections.Counter(); ver = collections.Counter()
    for v in d['vas']:
        p = 'queue/matched/%s/result.json' % v
        if not os.path.exists(p): bad['gone since'].append(v); continue
        r = json.load(open(p)); chats[r.get('chat')] += 1; ver[r.get('verifier')] += 1
        if (r.get('build') or 'unit') != 'unit': bad['non-unit build'].append(v)
        u = [(x['callee'], x['argument'] - 1) for x in r.get('ltcg') or [] if x['argument'] - 1 not in ap.get(x['callee'], ())]
        if u: bad['unreviewed argument'].append((v, u[0]))
        if state.get('0x%016X' % int(v, 16)) in ('middleware', 'protected', 'missing'): bad['library/protected now'].append(v)
        if '__restrict' in open('queue/matched/%s/candidate.cpp' % v, errors='replace').read(): bad['__restrict'].append(v)
        if any('run-once' in str(x) for x in r.get('pgo') or []): bad['pgoflag'].append(v)
    t = sorted(x[1] for x in d['commits'])
    print(k, len(d['commits']), 'commits', len(d['vas']), 'functions', t[0][:16], '..', t[-1][:16], 'verifier', dict(ver)); print('   chats', chats.most_common(8)); print('   ', {a: (len(b), b[:6]) for a, b in bad.items()})
