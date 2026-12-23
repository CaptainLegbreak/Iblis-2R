"""brief.py stops its disassembly where a function's jump tables start (0x14152DBA0 used to stop the tool: table bytes
read as a call to an address outside the image). Reads the image only."""
import sys
import capstone
from common import BASE, Image, functions, settings
import brief


def main():
    img = Image(settings()['image'])
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    bad = 0
    # function -> where its tables start (None: it has none)
    for va, want in ((0x14152DBA0, 0x14152FDA0), (0x140F600C0, 0x140F60664), (0x140FE21B0, None)):
        size = functions()['0x%016X' % va]['size']
        got = brief.table_start(img, va, size)
        ok = got == (want or va + size)
        for i in md.disasm(img.read(va - BASE, got - va), va):
            last = i
            if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x') and img.section(int(i.op_str, 16) - BASE) is None:
                ok = False
        ok = ok and last.mnemonic in ('ret', 'jmp', 'nop', 'int3')
        print('%-4s 0x%X: tables at 0x%X, last instruction %s' % ('ok' if ok else 'FAIL', va, got, last.mnemonic))
        bad += not ok
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
