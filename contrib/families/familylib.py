"""Shared helpers for the function-family generators in contrib/families/."""
import json, os, re, sys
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


_REG = None


def registry():
    global _REG
    if _REG is None:
        p = os.path.join(ROOT, 'build', 'registry.json')
        _REG = json.load(open(p)) if os.path.exists(p) else {'functions': {}, 'data': {}}
    return _REG


_NC = None


def names_csv_map():
    global _NC
    if _NC is None:
        _NC = {}
        p = os.path.join(ROOT, 'names.csv')
        if os.path.exists(p):
            import csv
            for row in csv.DictReader(open(p, newline='')):
                a = row.get('address', '')
                if a:
                    _NC[a.lower().split('0x')[-1].zfill(16).upper()] = row.get('name', '')
    return _NC


def _valid_ident(n):
    return bool(n and n != '__declspec' and re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', n))


def _name(entry, va, prefix):
    n = (entry or {}).get('name', '')
    if _valid_ident(n):
        return n
    nc = names_csv_map().get('%016X' % va, '')
    if _valid_ident(nc):
        return nc
    if nc and not nc.startswith('sub_') and not nc.startswith('g_'):
        return None
    return '%s%016X' % (prefix, va)


def fn_name(va):
    return _name(registry().get('functions', {}).get('0x%016X' % va), va, 'sub_')


def data_name(va):
    key = '0x%016X' % va
    for table in ('data', 'functions'):
        n = (registry().get(table, {}).get(key) or {}).get('name', '')
        if n:
            if n == '__declspec':
                return None
            if _valid_ident(n):
                return n
            return None
    return _name(None, va, 'g_')
