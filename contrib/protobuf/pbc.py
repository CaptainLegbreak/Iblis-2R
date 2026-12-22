import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import sys,os
sys.path.insert(0,R+'/tools');import common as C
import subprocess
def cl(src,obj,defs=(),incs=(W+'/ov',W+'/pt')):
    # same compiler and flags as match.py, with the overlay headers searched first
    s=C.settings();old=C.ROOT
    C.ROOT=W+'/ovroot'
    try: return C.compile_unit(src,obj,['/I'+'Z:'+i.replace('/','\\') for i in incs]+['/D'+d for d in defs])
    finally: C.ROOT=old
if __name__=='__main__':
    ok,o=cl(sys.argv[1],sys.argv[2],sys.argv[3:]);print(ok);print(o[:4500])
