# build.py VER [defs...] : compile the library's files, list functions with sizes; writes out/VER/*.obj
import sys,os,re,shutil,subprocess
sys.path[:0]=['/home/claude/iblis-2r/tools']; os.environ.pop('TMPDIR',None)
from common import *
v=sys.argv[1]; tag=sys.argv[2]; defs=sys.argv[3:]
S=f'/root/pcre/s{v}'; O=f'/root/pcre/out/{v}{tag}'; shutil.rmtree(O,ignore_errors=True); shutil.copytree(S+'/sljit',O+'/sljit')
for f in os.listdir(S):
    if re.match(r'(pcre_|pcre\.|ucp|config\.h|pcre)',f) and f.endswith(('.c','.h','.generic','.dist')) and not f.startswith(('pcre16','pcre32')): shutil.copy(S+'/'+f,O)
shutil.copy(O+'/pcre.h.generic',O+'/pcre.h'); shutil.copy(O+'/pcre_chartables.c.dist',O+'/pcre_chartables.c')
g=open(O+'/config.h.generic').read()
open(O+'/config.h','w').write(''.join('#define %s\n'%d.replace('=',' ',1) if '=' in d else '#define %s 1\n'%d for d in defs)+g)
srcs=[f'{O}/{f}' for f in sorted(os.listdir(O)) if f.endswith('.c') and f not in('pcre_printint.c',) and not f.startswith(('pcregrep','pcretest','pcredemo','pcre_jit_test'))]
from concurrent.futures import ThreadPoolExecutor
def one(s): 
    t=open(s).read(); open(s,'w').write('/* \n// iblis: lang:c\n*/\n'+t) if 0 else None
    return s,run_cl([s],s[:-2]+'.obj',['/TC','/DHAVE_CONFIG_H'])
with ThreadPoolExecutor(4) as ex:
    for s,(c,o) in ex.map(one,srcs):
        if c: print(os.path.basename(s),c,'\n'.join([l for l in o.splitlines() if 'error' in l][:3])[:400])
