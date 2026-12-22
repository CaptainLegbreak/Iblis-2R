# bounced.py : open functions whose last submission the verifier sent back and whose best source is still there.
# Most compare equal and only disagree with names or prototypes verified since: autofix.py, confix.py and subm.py settle those.
import json,glob,os
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../..'))
for h in sorted(glob.glob('queue/attempted/*/history.json')):
    v=h.split('/')[-2]
    if any(os.path.isdir(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json') or not os.path.exists(f'queue/attempted/{v}/best.cpp'): continue
    H=json.load(open(h))
    if 'could not reproduce' in (H[-1].get('reason') or ''): print(v,H[-1].get('chat'),(H[-1].get('last_problem') or '')[:100])
