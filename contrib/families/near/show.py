import sys,json;sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
import img
fn={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}
for a in sys.argv[1:]:
    v=int(a,16); print('=====',a,fn[v])
    print('\n'.join('%x %s %s'%(i.address-v,i.mnemonic,i.op_str.replace('qword ptr ','q').replace('dword ptr ','d').replace('byte ptr ','b')) for i in img.dis(v,fn[v])))
