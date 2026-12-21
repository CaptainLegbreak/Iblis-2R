"""The shared work queue, kept in git under queue/. Every change is one commit; the push is the lock.

  queue/claimed/<VA>.json          a claim: which chat holds the function, since when, in which batch
  queue/attempted/<VA>/            history.json (one entry per agent that tried it and let it go), best.cpp (the
                                   closest source anyone has got so far), NOTES.md (what each agent learned)
  queue/submitted/<VA>/            candidate.cpp, NOTES.md, result.json: EQUAL on a contributor's machine
  queue/matched/<VA>/              the same, after the verifier recompiled it and got EQUAL on its own machine

The cycle (AGENTS.md): a chat claims a batch of at most CLAIM_SIZE functions (build/config.json "claim_size", 7),
attempts each one, and then either submits it (EQUAL) or releases it. A release puts the function back in the pool
with the attempt recorded, for another agent to try; the chat that released it is never handed it again. A chat holds
one batch at a time: it claims the next only when everything it holds is submitted or released.

A chat that gives a function back untried (release.py --untried) is not handed it again either: queue/untried/<VA>.json
lists those chats. It is not an attempt, so it changes nothing else about the function's place in the queue.

Timestamps are UTC, written with a trailing Z: claims are read on other machines, in other time zones. Older entries
have no Z and were written in the writer's local time; they are read as this machine's local time, as before.

A claim older than CLAIM_HOURS is stale (its chat died or forgot it): the next claim.py releases it for the chat,
recording "claim expired", and the function is open again.

A VA is open when it is a target (not library code, not Arxan-protected, not verified) and nobody holds it. Folder
and file names are the VA's last 9 hex digits (14048FF00 for 0x000000014048FF00).
"""
import calendar, json, os, shutil, time
from common import *

CLAIM_SIZE = int(CFG.get('claim_size', 7))
CLAIM_HOURS = float(CFG.get('claim_hours', 8))
NOT_TARGETS = ('middleware', 'protected', 'missing', 'reconstructed')


def claim_file(va):
    return os.path.join(Q, 'claimed', short(va) + '.json')


def attempted_dir(va):
    return os.path.join(Q, 'attempted', short(va))


def history(va):
    p = os.path.join(attempted_dir(va), 'history.json')
    return json.load(open(p)) if os.path.exists(p) else []


def best_distance(hist):
    ds = [h['distance'] for h in hist if h.get('distance') is not None]
    return min(ds) if ds else None


def utc_now():
    """A queue timestamp: UTC, marked with a trailing Z, so every machine reads the same moment."""
    return time.strftime('%Y-%m-%d %H:%M:%SZ', time.gmtime())


def parse_time(s):
    """Seconds since the epoch for a queue timestamp. UTC when it ends in Z; an older one (no Z) was written in its
    writer's local time and is read in this machine's, as the tools did before 2026-12-20."""
    if s.endswith('Z'):
        return calendar.timegm(time.strptime(s[:-1], '%Y-%m-%d %H:%M:%S'))
    return time.mktime(time.strptime(s, '%Y-%m-%d %H:%M:%S'))


def untried_file(va):
    return os.path.join(Q, 'untried', short(va) + '.json')


def untried_chats():
    """{VA: [chats that gave it back untried]} from queue/untried/."""
    d = os.path.join(Q, 'untried')
    out = {}
    for f in (os.listdir(d) if os.path.isdir(d) else []):
        if f.endswith('.json'):
            try:
                out[va_key(f[:-5])] = [e.get('chat') for e in json.load(open(os.path.join(d, f)))]
            except ValueError:
                pass
    return out


def record_untried(va, chat, who, reason):
    """Remember that this chat gave the function back untried, so the queue does not hand it back to it."""
    os.makedirs(os.path.join(Q, 'untried'), exist_ok=True)
    p = untried_file(va)
    entries = json.load(open(p)) if os.path.exists(p) else []
    if not any(e.get('chat') == chat for e in entries):
        entries.append(dict(chat=chat, contributor=who, time=utc_now(), reason=reason[:300]))
    json.dump(entries, open(p, 'w'), indent=1)


def expired(info, now=None):
    try:
        t = parse_time(info['claimed'])
    except (KeyError, ValueError):
        return False
    return ((now or time.time()) - t) / 3600 > CLAIM_HOURS


def codex_paired():
    """VAs with an Iblis-Codex counterpart (build/codex_pairs.json)."""
    p = os.path.join(ROOT, 'build', 'codex_pairs.json')
    return {q['va'] for q in json.load(open(p))['pairs']} if os.path.exists(p) else set()


def tried_by(hist, chat):
    return any(h.get('chat') == chat for h in hist)


CLAIM_ORDER = CFG.get('claim_order', 'bottom-up')
_CALLGRAPH = None


def callgraph():
    """{VA: [direct callee VAs]} from build/callgraph.json (tools/callgraph.py), or {} before it is built."""
    global _CALLGRAPH
    if _CALLGRAPH is None:
        p = os.path.join(ROOT, 'build', 'callgraph.json')
        _CALLGRAPH = json.load(open(p))['callees'] if os.path.exists(p) else {}
    return _CALLGRAPH


def call_standing(funcs, st):
    """For every function: (direct callees still open, open callers waiting on it).

    A callee is resolved when it is submitted, verified, or not a target (library, Arxan, missing): its prototype and,
    if it is ours, its verified body exist. Callers are counted while they are still open: work they are waiting for."""
    def is_open(v):
        return funcs.get(v, {}).get('state') not in NOT_TARGETS and st.get(v, (None,))[0] not in ('submitted', 'matched')
    unresolved, waiting = {}, {}
    for caller, cs in callgraph().items():
        caller_open = is_open(caller)
        unresolved[caller] = sum(1 for c in cs if is_open(c))
        if caller_open:
            for c in cs:
                waiting[c] = waiting.get(c, 0) + 1
    return unresolved, waiting


def open_functions(filters, chat=None, order=None):
    """Open VAs in hand-out order, after filters (module, file, name, max_size, named, codex, fresh, tried).

    Order (claim_order in build/config.json, or order=):
      bottom-up (default): fewest attempts first (a function nobody has tried beats one that beat three agents), then
        functions whose direct callees are all resolved before those still waiting on one, the most-called first
        (open callers waiting on it: the ones LTCG most likely inlined into bigger functions), then functions with an
        Iblis-Codex body, then the smallest. A function's callees are handed out before it, so its agent can declare
        them, and inline their verified bodies where the original did.
      size: fewest attempts, then Iblis-Codex pairs, then the smallest (the order before 2026-12-16).
    A function this chat already tried is never handed back to it. Returns [(size, va, names row, attempts)]."""
    import csv
    order = order or CLAIM_ORDER
    funcs = functions()
    st = queue_state()
    unresolved, waiting = call_standing(funcs, st) if order == 'bottom-up' else ({}, {})
    names = {}
    with open(os.path.join(ROOT, 'names.csv')) as f:
        for r in csv.DictReader(f):
            names[r['address']] = r
    paired = codex_paired()
    skipped = untried_chats() if chat else {}
    out = []
    for va, fn in funcs.items():
        if fn['state'] in NOT_TARGETS:
            continue
        state, info = st.get(va, (None, {}))
        if state in ('submitted', 'matched'):
            continue
        if state == 'claimed' and not expired(info):
            continue
        hist = info.get('history', [])
        if chat and (tried_by(hist, chat) or chat in skipped.get(va, ())):
            continue
        r = names.get(va, {})
        if filters.get('module') and r.get('module') != filters['module']:
            continue
        if filters.get('file') and filters['file'].lower() not in r.get('file', '').lower():
            continue
        if filters.get('name') and filters['name'].lower() not in r.get('name', '').lower():
            continue
        if filters.get('max_size') and fn['size'] > filters['max_size']:
            continue
        if filters.get('min_size') and fn['size'] < filters['min_size']:
            continue
        if filters.get('named') and r.get('source', 'placeholder') == 'placeholder':
            continue
        if filters.get('codex') and va not in paired:
            continue
        if filters.get('fresh') and hist:
            continue
        if filters.get('tried') and not hist:
            continue
        if order == 'bottom-up':
            key = (len(hist), unresolved.get(va, 0) > 0, -waiting.get(va, 0), va not in paired, fn['size'])
        else:
            key = (len(hist), va not in paired, fn['size'])
        out.append((key, fn['size'], va, r, len(hist)))
    out.sort(key=lambda x: (x[0], x[2]))
    return [(size, va, r, n) for _, size, va, r, n in out]


def write_claim(va, chat, who, row, size, batch, via=''):
    os.makedirs(os.path.join(Q, 'claimed'), exist_ok=True)
    json.dump(dict(va=va_key(va), chat=chat, contributor=who, claimed=utc_now(),
                   batch=batch, size=size, name=row.get('name', ''), file=row.get('file', ''), via=via),
              open(claim_file(va), 'w'), indent=1)


def my_claims(chat=None, who=None):
    out = []
    for state, info in queue_state().values():
        if state == 'claimed' and (chat is None or info.get('chat') == chat) and (who is None or info.get('contributor') == who):
            out.append(info)
    return sorted(out, key=lambda i: i['size'])


def tries(va):
    p = os.path.join(WORK, short(va), 'tries.json')
    try:
        return json.load(open(p)) if os.path.exists(p) else []
    except ValueError:
        return []


def this_attempt(va):
    """What this machine's work folder says about the attempt: compiles, best distance, last problem."""
    t = tries(va)
    ds = [x['distance'] for x in t if x.get('distance') is not None]
    return dict(compiles=len(t), distance=min(ds) if ds else None,
                last_problem=(t[-1].get('first_problem') or t[-1]['status'])[:300] if t else '')


def release(va, reason, chat=None, who=None, expired_claim=False):
    """Give a claimed function back to the pool, recording the attempt (queue/attempted/<VA>/). Idempotent."""
    cf = claim_file(va)
    claim = json.load(open(cf)) if os.path.exists(cf) else {}
    d = attempted_dir(va)
    os.makedirs(d, exist_ok=True)
    hp = os.path.join(d, 'history.json')
    hist = json.load(open(hp)) if os.path.exists(hp) else []
    att = dict(compiles=0, distance=None, last_problem='') if expired_claim else this_attempt(va)
    entry = dict(chat=claim.get('chat') or chat, contributor=claim.get('contributor') or who or settings()['name'],
                 claimed=claim.get('claimed', ''), released=utc_now(),
                 reason=reason, **att)
    if not any(h.get('chat') == entry['chat'] and h.get('claimed') == entry['claimed'] for h in hist):
        hist.append(entry)
    wd = os.path.join(WORK, short(va))
    if not expired_claim:
        # the closest source anyone has reached stays with the function for the next agent
        old = best_distance(hist[:-1])
        mine = os.path.join(wd, 'best.cpp')
        if att['distance'] is not None and os.path.exists(mine) and (old is None or att['distance'] < old):
            shutil.copy(mine, os.path.join(d, 'best.cpp'))
            entry['best'] = True
        notes = os.path.join(wd, 'NOTES.md')
        if os.path.exists(notes) and open(notes).read().strip():
            with open(os.path.join(d, 'NOTES.md'), 'a') as f:
                f.write('\n## %s (%s), %s\n\n%s\n' % (entry['chat'], entry['contributor'], entry['released'],
                                                     open(notes).read().strip()))
    json.dump(hist, open(hp, 'w'), indent=1)
    if os.path.exists(cf):
        os.remove(cf)
    return entry


def file_submission(va, result=None):
    """Copy the work folder's source, notes and result into queue/submitted/<VA>/ and drop the claim. The attempt
    history goes with it (result.json "history"), and queue/attempted/<VA>/ is removed: the function is done."""
    src_dir = os.path.join(WORK, short(va))
    dst = os.path.join(Q, 'submitted', short(va))
    if os.path.isdir(dst):
        shutil.rmtree(dst)
    os.makedirs(dst)
    for f in ('candidate.cpp', 'NOTES.md'):
        if os.path.exists(os.path.join(src_dir, f)):
            shutil.copy(os.path.join(src_dir, f), dst)
    res = dict(result or {})
    claim = json.load(open(claim_file(va))) if os.path.exists(claim_file(va)) else {}
    res['contributor'] = claim.get('contributor') or settings()['name']
    if claim.get('chat'):
        res['chat'] = claim['chat']
    res['attempts'] = len(attempts(va))
    res['history'] = history(va)
    res.pop('compared', None)
    json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)
    if os.path.exists(claim_file(va)):
        os.remove(claim_file(va))
    if os.path.isdir(attempted_dir(va)):
        shutil.rmtree(attempted_dir(va))
