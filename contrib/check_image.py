#!/usr/bin/env python3
"""Check a staged image by recompiling verified functions against it, for an image whose SHA-256 is not the one
pinned in build/config.json (for example the owner's D2R-decoded-analysis.exe, which is a different file layout of
the same build: same PE timestamp and size of image, pointers at 0x140000000, no zeroed code pages).

  python3 contrib/check_image.py [N] [seed]      recompile 0x14002CA70 (setup's self-test) and N random verified functions

Reads ~/.iblis-2r.json (written by contrib/cloud_lane_setup.sh or tools/setup.py). Prints one line per function and
exits non-zero if any function's bytes differ. INCONSISTENT counts as a byte match: it means the bytes are equal but
an older verified source no longer agrees with the current tree's names (docs/CONSISTENCY.md), which is not about the
image. Nothing is logged and nothing in queue/ changes.
"""
import collections, os, random, shutil, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)
import common, match   # noqa: E402

n = int(sys.argv[1]) if len(sys.argv) > 1 else 50
seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
img = common.Image(common.settings()['image'])
mdir = os.path.join(ROOT, 'queue', 'matched')
vas = sorted(d for d in os.listdir(mdir) if os.path.isdir(os.path.join(mdir, d)))
random.seed(seed)
pick = [vas[0]] + random.sample(vas[1:], min(n, len(vas) - 1))
counts, bad = collections.Counter(), []
for key in pick:
    tmp = tempfile.mkdtemp(prefix='iblis-imgcheck-')
    shutil.copy(os.path.join(mdir, key, 'candidate.cpp'), tmp)
    try:
        r = match.run(common.va_key(key), os.path.join(tmp, 'candidate.cpp'), img, log=False)
        status, problem = r['status'], (r.get('problems') or [''])[0]
    except Exception as e:   # a tool error is reported, not hidden
        status, problem = 'ERROR', repr(e)[:200]
    shutil.rmtree(tmp, ignore_errors=True)
    counts[status] += 1
    if status not in ('EQUAL', 'INCONSISTENT'):
        bad.append((key, status, problem[:200]))
    print(key, status, flush=True)
print(dict(counts))
for b in bad:
    print('BYTES DIFFER', *b)
sys.exit(1 if bad else 0)
