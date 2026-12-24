#!/usr/bin/env python3
"""Turn D2R 93847's verified source of a function into a draft for this build.

  port93847.py <VA>

Reads refs/d2r93847/<VA>.cpp (brief.py says when there is one) and writes work/<VA>/port93847_draft.cpp:
  - every address marker naming a 93847 function paired with one of this build's, or a function or global whose
    address same-code pairs map (build/d2r93847.json "addresses"), gets this build's address;
  - a callee 93847 verified but that has no pair here is listed as INLINE?: LTCG may have inlined it, and its
    93847 body is in refs/d2r93847/inline/;
  - a marker with no pair here (a callee nobody paired yet, or a global: data moved between the builds) becomes
    `0xUNPAIRED_<93847 address>`, which match.py --dry refuses until you put this build's address there (the brief's
    References and Call graph list them);
  - a name that embeds a paired 93847 address (sub_00000001405D2040_MakeHeap) takes this build's address;
  - `#line` directives go: the retail build has no assert file or line, and D2Assert.h here makes D2_ASSERT retail.
It writes a draft and nothing else: read it, copy it to candidate.cpp, match it. A callee whose name here differs
from the 93847 source's makes match.py report INCONSISTENT: rename it to this build's name (names.csv).
"""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

if len(sys.argv) != 2:
    die(__doc__)
vk = va_key(sys.argv[1])
src_p = os.path.join(ROOT, 'refs', 'd2r93847', short(vk) + '.cpp')
if not os.path.exists(src_p):
    die('no 93847 source for %s (refs/d2r93847/%s.cpp); the brief says whether there is one' % (vk, short(vk)))
pairs = json.load(open(os.path.join(ROOT, 'build', 'd2r93847.json')))['pairs']
db = json.load(open(os.path.join(ROOT, 'build', 'd2r93847.json')))
here = dict(db.get('addresses', {}))
here.update({r['va93847']: r['va'] for r in pairs})

mine = next(r for r in pairs if r['va'] == vk)
text = open(src_p, errors='replace').read()

unpaired, moved = [], 0


def remap(hexva):
    global moved
    old = va_key(hexva)
    if old == mine['va93847']:
        moved += 1
        return vk
    if old in here:
        moved += 1
        return here[old]
    unpaired.append(old)
    return '0xUNPAIRED_' + old[2:]


def rename(m):
    """An identifier that embeds a paired 93847 address (sub_00000001405D2040_MakeHeap) takes this build's."""
    global renamed
    old = va_key(m.group(2))
    new = vk if old == mine['va93847'] else here.get(old)
    if not new:
        return m.group(0)
    renamed += 1
    return m.group(1) + (new[2:] if len(m.group(2)) == 16 else short(new))


renamed = 0
out, dropped = [], 0
for line in text.splitlines():
    if re.match(r'\s*#\s*line\b', line):
        dropped += 1
        continue
    line = re.sub(r'(//\s*)0x([0-9A-Fa-f]{9,16})\b', lambda m: m.group(1) + remap(m.group(2)), line)
    code, sep, comment = line.partition('//')
    code = re.sub(r'(\b[A-Za-z_]\w*?)((?:0000000)?14[0-9A-Fa-f]{7})(?![0-9A-Fa-f])', rename, code)
    out.append(code + sep + comment)

warn = []
body = '\n'.join(out)
if 'D2_VERIFY' in body:
    warn.append('D2_VERIFY: no retail form is verified yet in this build; check the disassembly at that site.')
if re.search(r'D2DetailedAssertSite|D2_Report\w+\(', body):
    warn.append('a hand-written assert record (D2DetailedAssertSite / D2_Report*, a BC_ASSERT): the retail build '
                'compiles BC_ASSERT out entirely, so delete the whole check (0x140086A40 matched that way).')
head = ['// Ported from D2R 93847 %s by tools/port93847.py (pair: %s, %s). The 93847 comments below are kept.'
        % (mine['va93847'], mine['method'], mine['confidence'])]
bodies = db.get('inline_bodies', {})
if unpaired:
    head.append('// UNPAIRED markers (put this build\'s address there): ' + ', '.join(sorted(set(unpaired))))
    for u in sorted(set(unpaired) & set(bodies)):
        head.append('// INLINE? %s has no pair here, and 93847 verified it: %s. If the original has no call where this one '
                    'is called, LTCG inlined it: define it `inline` (no marker) with that body.' % (u, bodies[u]))
head += ['// WARNING: ' + w for w in warn]
d = os.path.join(ROOT, 'work', short(vk))
os.makedirs(d, exist_ok=True)
dst = os.path.join(d, 'port93847_draft.cpp')
open(dst, 'w').write('\n'.join(head) + '\n' + body + '\n')
print('%s: %d address(es) moved to this build, %d name(s) renamed, %d unpaired, %d #line removed%s'
      % (os.path.relpath(dst, ROOT), moved, renamed, len(set(unpaired)), dropped, ''.join('; ' + w for w in warn)))
