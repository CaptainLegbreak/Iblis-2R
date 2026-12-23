# autofix.py VA: loop match --scratch, repairing markers, default_instance class names, verified names, simple prototypes
import sys, os, re, subprocess, json
os.chdir('/home/claude/iblis-2r'); os.environ['IBLIS_CHAT'] = '2r-l18v'
va = sys.argv[1].upper().replace('0X', '')
f = f'work/{va}/candidate.cpp'
reg = json.load(open('build/registry.json'))
def regproto(a):
    k = '0x%016X' % a
    e = reg.get(k)
    if isinstance(e, dict): return e.get('proto')
    if isinstance(reg, dict):
        for sub in reg.values():
            if isinstance(sub, dict) and k in sub: return sub[k].get('proto')
BUILTIN = {'void','char','int','long','short','unsigned','bool','float','double','const','signed'}
def params(args):
    if args.strip() in ('', 'void'): return ''
    ps = []; depth = 0; cur = ''
    for c in args:
        if c in '(<': depth += 1
        if c in ')>': depth -= 1
        if c == ',' and depth == 0: ps.append(cur); cur = ''
        else: cur += c
    ps.append(cur)
    out = []
    for i, p in enumerate(ps):
        p = p.strip().replace('const*', 'const *')
        if '(*)' in p: out.append(p.replace('(*)', f'(*p{i})'))
        else: out.append(f'{p} p{i}')
    return ', '.join(out)
def fwd(t, src):
    base = re.sub(r'[\s\*&]|const', '', t)
    if base and base not in BUILTIN and not re.search(r'\b(struct|class)\s+' + re.escape(base) + r'\b', src) and '::' not in base:
        return f'struct {base};\n'
    return ''
last = ''
for it in range(20):
    out = subprocess.run(['python3', 'tools/match.py', '--scratch', '0x' + va], capture_output=True, text=True, timeout=600).stdout
    lines = out.splitlines(); verdict = lines[1] if len(lines) > 1 else out
    src = open(f).read(); new = src
    m = re.search(r'(\S+) is marked 0x([0-9a-f]+) but the original uses 0x([0-9a-f]+)', out)
    if m:
        name, bad, good = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        B, G = '%016X' % bad, '%016X' % good
        if name.endswith('::default_instance_'):
            cls = name[:-len('::default_instance_')]; p = regproto(good)
            new = new.replace(B, G)
            if p:
                t = p.rstrip('*').strip()
                new = re.sub(r'\b' + re.escape(cls) + r'\b', t, new)
        else:
            b9, g9 = '%X' % bad, '%X' % good
            new = new.replace(B, G); new = re.sub(r'sub_0*' + b9 + r'\b', 'sub_' + G, new); new = re.sub('_' + b9 + r'\b', '_' + g9, new)
    elif 'INCONSISTENT' in verdict:
        for l in lines:
            m1 = re.search(r'candidate\.cpp:(\d+): 0x([0-9A-F]+) is (\S+) in the verified tree', l)
            m2 = re.search(r'candidate\.cpp:(\d+): function (\S+) is declared .* here but (.+?)\((.*)\) by its (?:definition|declarations)', l)
            m3 = re.search(r'candidate\.cpp:(\d+): global (\S+) is declared .* here but (.+?) by its', l)
            if m1:
                addr, nm = m1.group(2), m1.group(3)
                for old in re.findall(r'\b\w*' + addr + r'\b', new):
                    if old != nm and not old.startswith('0x'): new = re.sub(r'\b' + old + r'\b', nm, new)
            elif m2:
                ln, fn, ret, args = int(m2.group(1)), m2.group(2), m2.group(3), m2.group(4)
                ls = new.split('\n'); old = ls[ln - 1]
                if re.match(r'\s*[\w\s\*&:<>]*\b' + re.escape(fn) + r'\s*\(', old) and ';' in old:
                    cm = old[old.index(';'):]
                    ls[ln - 1] = f'{ret} {fn}({params(args)})' + cm
                    pre = fwd(ret, new) + ''.join(fwd(a, new) for a in args.split(','))
                    if pre: ls[ln - 1] = pre + ls[ln - 1]
                    new = '\n'.join(ls)
            elif m3:
                ln, g, t = int(m3.group(1)), m3.group(2), m3.group(3)
                ls = new.split('\n'); old = ls[ln - 1]
                if g in old and old.lstrip().startswith('extern') and '[' not in t:
                    cm = old[old.index(';'):] if ';' in old else ';'
                    ls[ln - 1] = fwd(t, new) + f'extern {t} {g}' + cm
                    new = '\n'.join(ls)
    if new == src: break
    open(f, 'w').write(new)
print(va, verdict.strip()[:60], '|', ' '.join(l.strip() for l in lines[2:4])[:260])
