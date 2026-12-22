#!/usr/bin/env python3
"""Checks for match.py's note on a target outside the image (Comparer.misread). Run after changing those messages.

The note is wording only: every case below must raise or accept exactly as it did without it.
1. A marked callee, an unmarked one and an import whose field resolves outside the image: refused, with the note.
2. Must not appear: the same three with a wrong address inside the image are refused without the note.
3. A marker that agrees is accepted.
4. The address tools/family.py and the near/ scripts read out of the message is still found in it.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import match as M

NOTE = 'outside the image'
INSIDE, OUTSIDE, MARK = 0x1400DF4A0, 0x19E6D2A4E, 0x1400DF760


class NoObject:
    symbols = {}

    def defined(self, sym):
        return False


c = M.Comparer(Image(settings()['image']), NoObject(), {}, {'Callee': MARK})
fails = []


def say(name, S):
    """The message reference() raises, or None when it accepts."""
    try:
        c.reference(dict(name=name, idx=0, type=0x20, cls=2, sec=0, value=0), S, 0, 'f+0x10')
    except M.Mismatch as e:
        return str(e)


for name in ('?Callee@@YAXXZ', '?Unmarked@@YAXXZ', '__imp_NoSuchImport'):
    out, near = say(name, OUTSIDE), say(name, INSIDE)
    if not out or NOTE not in out or 'block order' not in out:
        fails.append('1: %s outside the image: %r' % (name, out))
    if not near or NOTE in near:
        fails.append('2: %s inside the image: %r' % (name, near))
if say('?Callee@@YAXXZ', MARK) is not None:
    fails.append('3: an agreeing marker was refused')
m = re.search(r'is marked 0x([0-9a-f]+) but the original uses 0x([0-9a-f]+)', say('?Callee@@YAXXZ', OUTSIDE) or '')
if not m or [int(x, 16) for x in m.groups()] != [MARK, OUTSIDE]:
    fails.append('4: the addresses can no longer be read out of the message')
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: the note appears only for targets outside the image, and no verdict changes')
