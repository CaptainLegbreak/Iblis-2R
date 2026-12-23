"""common header pieces for path/loader functions"""
import sys; sys.path.insert(0,'/root/s/tx'); import i1
def base(V,bh=1,std=True):
    s=(('// iblis: std:c++17\n' if std else '')+i1.SH.replace('@M@',i1.MK['obj'])).replace('1407F0B30','@').replace('@',V)
    if bh: s=s.replace('    if (pText && *pText)\n        nHas = 1;','    const bool bHas = pText && *pText;\n    if (bHas)\n        nHas = 1;')
    s=s.replace('    if (pText && *pText)\n        nHas = 1;','    if (pText && *pText)\n        nHas = 1;')
    i=s.index('\nstruct Loader_'); return s[:i+1]
