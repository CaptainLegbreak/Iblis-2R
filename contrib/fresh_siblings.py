"""Single-build matching for repeated functions with verified C++ siblings.
Run only in a disposable Linux CI checkout after contrib/wine_pilot.sh passes.
Never emits image bytes, object files or disassembly to logs or Git.
"""
import collections
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time

import capstone
sys.path.insert(0, str(Path('tools').resolve()))
import common as C
import consistency
import match
import workqueue as Q

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
image = C.Image(C.settings()['image'])
registry = consistency.registry()
rip = re.compile(r'\brip ([+-]) (0x[0-9a-f]+|\d+)')
immediate = re.compile(r', (0x[0-9a-f]+|\d+)$')
address = re.compile(r'(?i)(?<![0-9a-f])(0{0,7}14[0-9a-f]{7})(?![0-9a-f])')
number = re.compile(r'(?i)(?<![\w.])(?:0x[0-9a-f]+|[1-9]\d*)(?=[ul]*\b)')


def signature(va, size):
    # Preserve registers, memory operands, branch distances and instruction sizes.
    # Record direct destinations separately, keeping their aliasing relationships.
    code = image.read(va-C.BASE, size)
    refs, values, ops = [], [], []
    end = va
    for pc, length, inst, args in md.disasm_lite(code, va):
        end = pc + length
        m = rip.search(args)
        if m:
            addr = end + int(m[2], 0) * (1 if m[1] == '+' else -1)
            refs.append(addr)
            args = args[:m.start()] + 'rip@' + args[m.end():]
        elif (inst.startswith('j') or inst == 'call') and args.startswith('0x'):
            addr = int(args, 16)
            if va <= addr < va + size:
                args = 'local' + str(addr-va)
            else:
                refs.append(addr)
                args = '@'
        elif inst in ('mov','cmp','add','sub','or','and','xor','imul','test') and (m := immediate.search(args)):
            value = int(m[1], 0)
            if 10 <= value <= 0xffffffff:
                values.append(value)
                args = args[:m.start()] + ', #'
        ops.append((length, inst, args))
    if end != va + size:
        return None
    return hashlib.sha256(repr(ops).encode()).digest(), refs, values


def pair(a, b):
    mapping = dict(zip(a, b))
    if len(set(mapping.values())) != len(mapping) or any(mapping[x] != y for x, y in zip(a, b)):
        return None
    return {x:y for x,y in mapping.items() if x != y}


def adapt(src, dst, orig, target):
    refs = pair([src]+orig[1], [dst]+target[1])
    literals = pair(orig[2], target[2])
    if not refs or literals is None or len(literals) > 3:
        return
    path = Path('queue/matched') / C.short(src) / 'candidate.cpp'
    if not path.is_file():
        return
    text = path.read_text(errors='replace')
    if 'iblis: differs' in text or 'non-original:' in text:
        return
    defs, decls = C.markers(path)
    if len(defs) != 1 or set(defs.values()) != {src}:
        return
    if not set(refs).issubset({src, *decls.values()}):
        return
    if any(old in defs.values() and not name.startswith('sub_') for name,old in defs.items()):
        return
    # Only retarget address-specific identifiers. Never give a new callee an
    # established name from a different address or alter a type to mask a disagreement.
    for name, old in {**defs, **decls}.items():
        if old in refs and C.short(old) not in name.upper():
            return
    def relocate(m):
        old = int(m[1], 16)
        return ('%0*X' % (len(m[1]), refs[old])) if old in refs else m[1]
    text = address.sub(relocate, text)
    if literals:
        # Only change unique explicit C++ literals. Skip ambiguous expressions.
        occurrences = collections.Counter(int(x[0],0) for x in number.finditer(text))
        if any(occurrences[v] != 1 for v in literals):
            return
        def update(m):
            old = int(m[0], 0)
            if old not in literals:
                return m[0]
            return ('0x%X' if m[0].lower().startswith('0x') else '%d') % literals[old]
        text = number.sub(update, text)
    return text


def candidates():
    catalog = C.functions()
    skipped = {C.va_key(line.split()[0]) for line in Path('tools/skip_list.txt').read_text().splitlines()
               if line.strip() and not line.startswith('#')}
    eligible = [(n, int(v,16)) for n,v,row,_ in Q.open_functions(dict(fresh=True))
                if v not in skipped and row.get('source') == 'placeholder' and n <= 2048]
    sizes = {n for n,v in eligible}
    donors = collections.defaultdict(list)
    for va,(state,info) in C.queue_state().items():
        if state != 'matched' or info.get('status') != 'MATCHED':
            continue
        if not info.get('target','').startswith('sub_') or info.get('restored'):
            continue
        size = catalog.get(va,{}).get('size')
        if size not in sizes:
            continue
        key = signature(int(va,16),size)
        if key:
            donors[key[0]].append((int(va,16),key))
    viable, collisions = {}, 0
    with tempfile.TemporaryDirectory() as folder:
        test = Path(folder) / 'candidate.cpp'
        for size,va in eligible:
            sig = signature(va,size)
            if not sig or sig[0] not in donors:
                continue
            collisions += 1
            nearest = sorted(donors[sig[0]], key=lambda x: (x[1][2] != sig[2], abs(x[0]-va)))
            for src,orig in nearest[:10]:
                code = adapt(src,va,orig,sig)
                if not code:
                    continue
                test.write_text(code)
                if match.dry_check(str(test),va) or consistency.check(str(test),C.va_key(va),reg=registry):
                    continue
                viable[C.va_key(va)] = (src,code)
                break
    print('CANDIDATES eligible=%d shapes=%d ready=%d' % (len(eligible),collisions,len(viable)),flush=True)
    return viable

def tool(name, *args, chat=None, required=True):
    env = dict(os.environ)
    if chat:
        env['IBLIS_CHAT'] = chat
    proc = subprocess.run([sys.executable, 'tools/'+name+'.py', *args],
                          env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          text=True, errors='replace')
    if required and proc.returncode:
        # Do not forward compiler diagnostics, source or disassembly to Actions logs.
        detail = next((s[:160] for s in proc.stdout.splitlines()
                       if s.startswith(('error: could not push','error: git','error: the lock',
                                        'error: missing','Permission denied','remote: Permission'))), '')
        raise RuntimeError('%s failed (%s) %s' % (name, proc.returncode, detail))
    return proc.returncode == 0


def attempt(chat,va,proposal):
    source,code = proposal
    work = Path(C.WORK)/C.short(va)
    if not tool('brief',va,chat=chat,required=False):
        return False, 'brief generation failed, did not compile'
    brief = (work/'BRIEF.md').read_text()
    if (work/'ATTEMPTS.md').exists() or va not in brief:
        return False, 'unexpected existing attempt or missing target in brief'
    (work/'candidate.cpp').write_text(code)
    if not tool('match',va,'--dry',chat=chat,required=False):
        return False, 'source preflight changed before compile'
    if not tool('match',va,'--scratch',chat=chat,required=False):
        return False, 'scratch'
    if not tool('match',va,chat=chat,required=False):
        return False, 'logged comparison'
    result = json.loads((work/'last_compare.json').read_text())
    if result['status'] != 'EQUAL' or va not in result['functions_verified'] or result.get('restored'):
        return False, 'incomplete unmodified comparison'
    (work/'NOTES.md').write_text('Adapted from the verified C++ sibling at '+C.va_key(source)+
        '. The instruction sequence and operand layout agree. Both scratch and logged comparisons returned EQUAL.\n')
    print('EQUAL',va,'sibling',C.va_key(source),'chat',chat,flush=True)
    return True, ''


def active(chat):
    return [c['va'] for c in Q.my_claims(chat,C.settings()['name'])]


def release(chat,va,reason,source):
    history = Q.tries(va)
    if history:
        last = history[-1]
        detail = 'sibling %s with remapped operands, %s returned %s' % (C.va_key(source),reason,last['status'])
        if last.get('distance') is not None:
            detail += ', match distance %s' % last['distance']
        tool('release',va,detail,'--chat',chat)
    else:
        tool('release',va,'--untried',reason,'--chat',chat)
    print('RELEASE',chat,va,reason,flush=True)


def batch(groups, proposals):
    # Keep git steps on one thread. Claims have distinct chats, candidate paths and outputs.
    held, outcomes, submitted = {}, {}, 0
    try:
        for chat,options in groups:
            selection = Path(C.WORK)/(chat+'.txt')
            selection.parent.mkdir(exist_ok=True)
            selection.write_text('\n'.join(options)+'\n')
            held[chat] = []
            tool('claim','--fresh','--chat',chat,'--count',str(len(options)),'--list',str(selection),chat=chat)
            held[chat] = active(chat)
            if not set(held[chat]).issubset(options):
                raise RuntimeError('unexpected claim set')
            print('CLAIM',chat,*held[chat],flush=True)
        with concurrent.futures.ThreadPoolExecutor(max_workers=len(held)) as pool:
            def lane(chat):
                return {va:attempt(chat,va,proposals[va]) for va in held[chat]}
            pending = {pool.submit(lane,chat):chat for chat in held}
            for future in concurrent.futures.as_completed(pending):
                outcomes[pending[future]] = future.result()
        for chat,items in outcomes.items():
            ready = [v for v,(ok,reason) in items.items() if ok]
            if ready:
                tool('submit',*ready,chat=chat)
                for va in ready:
                    dest = Path('queue/submitted') / C.short(va) / 'result.json'
                    if not dest.exists():
                        dest = Path('queue/matched') / C.short(va) / 'result.json'
                    record = json.loads(dest.read_text())
                    if record.get('chat') != chat or record.get('status') not in ('EQUAL','MATCHED'):
                        raise RuntimeError('submission identity mismatch')
                    print('SUBMIT',chat,va,record['status'],flush=True)
                    submitted += 1
            for va,(ok,reason) in items.items():
                if not ok:
                    release(chat,va,reason,proposals[va][0])
        return submitted
    finally:
        for chat,options in groups:
            if chat not in held:
                continue
            for va in active(chat):
                if va in options:
                    release(chat,va,'interrupted during verified sibling attempt',proposals[va][0])


def main():
    if os.environ.get('GITHUB_ACTIONS') != 'true' or C.settings()['runner'] != 'wine':
        sys.exit('GitHub-hosted Wine job required')
    if C.sha256(C.settings()['image']) not in (C.CFG['image']['sha256'], 'befa2da00594b25c24c1b89c5a5d113444d76c9ebda483ac87edd503e4696b88'):
        sys.exit('Unknown input')
    for name in json.loads(Path('build/verified_state.json').read_text())['files']:
        if name.startswith('tools/') and C.sha256(name) != C.sha256(Path('..') / name):
            sys.exit('Checkout differs from the pilot tool at ' + name)
    if C.git('branch','--show-current').stdout.strip() != 'main':
        sys.exit('Expected a separate main checkout')
    used = set(re.findall(r'\b2r-[a-z0-9]{4}\b',C.git('grep','-hoE','2r-[a-z0-9]{4}','--','queue',check=False).stdout))
    def new_id():
        while True:
            chat = C.new_chat_id()
            if chat not in used:
                used.add(chat)
                return chat
    deadline = time.monotonic()+1200
    tool('board','--open','10')
    proposals = candidates()
    if not proposals:
        sys.exit('No fresh sibling candidates. Queue untouched.')
    waiting = collections.deque(proposals)
    pilot = new_id()
    count = 0
    while waiting and not count and time.monotonic() < deadline:
        count = batch([(pilot,[waiting.popleft()])],proposals)
    if not count:
        sys.exit('No successful pilot submission. Parallel lanes remained closed.')
    print('GRIND pilot submitted',pilot,flush=True)
    if not waiting:
        print('GRIND no further fresh siblings',flush=True)
        return
    # MSVC is CPU bound. Each lane also spends time waiting on Wine and queue I/O.
    width = min(len(waiting),2*len(os.sched_getaffinity(0)))
    chats = [pilot]+[new_id() for _ in range(width-1)]
    print('GRIND active chat IDs',*chats,flush=True)
    while waiting and time.monotonic() < deadline:
        groups = [(chat,[]) for chat in chats]
        for i in range(min(len(waiting),len(chats)*Q.CLAIM_SIZE)):
            groups[i%len(chats)][1].append(waiting.popleft())
        count += batch([(chat,vas) for chat,vas in groups if vas],proposals)
    print('GRIND submitted',count,'unclaimed candidates remaining',len(waiting),flush=True)


if __name__ == '__main__':
    main()
