# usage: scope.py <image> <va>  -- print unwind handler data (C scope table) for a function
import sys, struct
data = open(sys.argv[1], 'rb').read(); va = int(sys.argv[2], 16); base = 0x140000000
pe = struct.unpack_from('<I', data, 0x3c)[0]
nsec = struct.unpack_from('<H', data, pe + 6)[0]; opt = struct.unpack_from('<H', data, pe + 20)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i
    vs, sva, rs, ro = struct.unpack_from('<IIII', data, o + 8); secs.append((sva, vs, ro))
def off(rva):
    for s, vs, ro in secs:
        if s <= rva < s + vs: return ro + rva - s
exc_rva, exc_size = struct.unpack_from('<II', data, pe + 24 + 112 + 3 * 8)
o = off(exc_rva)
for i in range(exc_size // 12):
    b, e, u = struct.unpack_from('<III', data, o + 12 * i)
    if b == va - base:
        uo = off(u); ver, plen, cnt, fr = data[uo], data[uo+1], data[uo+2], data[uo+3]
        h = uo + 4 + ((cnt + 1) & ~1) * 2
        handler = struct.unpack_from('<I', data, h)[0]
        n = struct.unpack_from('<I', data, h + 4)[0]
        print('func %x-%x handler %x scopes %d' % (b + base, e + base, handler + base, n))
        for k in range(n):
            bb, ee, hh, tt = struct.unpack_from('<IIII', data, h + 8 + 16 * k)
            print('  try %x-%x filter %x target %x' % (bb + base, ee + base, hh + base if hh > 1 else hh, tt + base if tt else 0))
