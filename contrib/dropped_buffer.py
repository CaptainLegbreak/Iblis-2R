#!/usr/bin/env python3
"""Try the "dropped byte buffer" on released functions.

Puts a small inline helper with a byte buffer that the compiler drops again into the best source of each function
(queue/attempted/<VA>/best.cpp) and compares it with match.py --scratch. See docs/MATCHING_LESSONS.md, "The original keeps a
temporary in its own frame". Nothing is written outside work/<VA>/dropped/.

  python3 contrib/dropped_buffer.py 0x1406B06F0 0x1410322D0
  python3 contrib/dropped_buffer.py --list vas.txt
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HELPER = '''// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_%s(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

'''


def inject(va, source):
    marker = re.search(r'^// 0x0*%s\b.*$' % va, source, re.M | re.I)
    brace = source.find('{', marker.end()) if marker else -1
    if brace < 0:
        return None
    body = source[:brace + 1] + '\n    DroppedBuffer_%s(3);' % va + source[brace + 1:]
    at = marker.start()
    plain = re.sub(r'//[^\n]*', '', body[:at])
    if plain.count('{') > plain.count('}'):      # the marker is inside a class: put the helper after the includes
        ends = [m.end() for m in re.finditer(r'^#\w+[^\n]*\n', body[:at], re.M)]
        at = ends[-1] if ends else 0
    return body[:at] + HELPER % va + body[at:]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('vas', nargs='*')
    parser.add_argument('--list', help='file with one address per line')
    args = parser.parse_args()
    vas = args.vas + (open(args.list).read().split() if args.list else [])
    for va in vas:
        va = re.sub(r'^0x0*', '', va, flags=re.I).upper()
        best = os.path.join(ROOT, 'queue', 'attempted', va, 'best.cpp')
        if not os.path.exists(best):
            print(va, 'no best.cpp')
            continue
        source = inject(va, open(best, encoding='utf-8', errors='replace').read())
        if source is None:
            print(va, 'no marker')
            continue
        folder = os.path.join(ROOT, 'work', va, 'dropped')
        os.makedirs(folder, exist_ok=True)
        path = os.path.join(folder, 'candidate.cpp')
        open(path, 'w', encoding='utf-8').write(source)
        run = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'match.py'), '0x' + va, '--scratch', '--src', path],
                             capture_output=True, text=True, cwd=ROOT)
        lines = [x.strip() for x in run.stdout.splitlines() if x.strip() and not x.startswith('(scratch')]
        print(va, ' | '.join(lines[:2])[:220], flush=True)


if __name__ == '__main__':
    main()
