"""Shared helpers for the function-family generators in contrib/families/."""
import json, os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from common import Image, settings   # noqa: E402

BASE = 0x140000000


def image():
    return Image(settings()['image'])


def functions():
    return json.load(open(os.path.join(ROOT, 'build', 'functions.json')))['functions']


def taken():
    """Hex VAs (no 0x, upper case) that are matched, submitted or claimed."""
    st = set()
    q = os.path.join(ROOT, 'queue')
    for sub in ('matched', 'submitted', 'claimed'):
        d = os.path.join(q, sub)
        if os.path.isdir(d):
            st.update(x.upper() for x in os.listdir(d))
    return st


def short(va):
    return '%X' % va


def full(va):
    return '%016X' % va
