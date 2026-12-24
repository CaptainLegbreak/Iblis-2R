import json,struct,pefile,capstone,hashlib,collections,pickle,difflib,sys,bisect
B=0x140000000
def load(path,fj):
    pe=pefile.PE(path,fast_load=True); im=pe.get_memory_mapped_image(max_virtual_address=0x10000000)+b'\0'*64
    j=json.load(open(fj)); F={int(v[0],16)-B:(v[1],v[2]) for v in j['functions']}
    for a,n,r in j['fragments']: F.setdefault(int(a,16)-B,(n,'frag'))
    sec={s.Name.rstrip(b'\0').decode():(s.VirtualAddress,s.VirtualAddress+max(s.Misc_VirtualSize,s.SizeOfRawData)) for s in pe.sections}
    return im,F,sec
md=capstone.Cs(3,8); md.detail=True
def scan(im,F,sec):
    out={}; lim=sec['.reloc'][0]
    for a,(n,st) in F.items():
        b=a+n; code=bytearray(im[a:b]); refs=[]; ins=[]; off=0
        for x in md.disasm(bytes(im[a:b]),a):
            o=x.address-a; k=None
            if x.disp_offset and x.disp_size==4:
                d=struct.unpack_from('<i',im,x.address+x.disp_offset)[0]
                if (im[x.address+x.modrm_offset]&0xC7)==5: k=('m',x.address+x.size+d)
                elif 0x1000<=d<lim and d>=0x8000: k=('r',d)
                if k: code[o+x.disp_offset:o+x.disp_offset+4]=b'\0'*4
            if not k and x.size>=5 and (x.bytes[0] in(0xE8,0xE9) or x.bytes[0]==0x0F and 0x80<=x.bytes[1]<0x90):
                t=x.operands[0].imm
                if not a<=t<b: k=('c',t); code[o+x.size-4:o+x.size]=b'\0'*4
            t_=bytes(code[o:o+x.size])
            if k: refs.append((o,k[0],k[1]))
            ins.append((t_ if not(x.bytes[0]&0xF0==0x70 or x.bytes[0]==0xEB or x.bytes[0]==0x0F and 0x80<=x.bytes[1]<0x90) else t_[:1], k)); off=o+x.size
        for o in range((off+3)&~3,n-3,4):
            v=struct.unpack_from('<I',code,o)[0]
            if a<=v<b: struct.pack_into('<I',code,o,v-a)
        out[a]=(n,hashlib.sha1(code).hexdigest(),refs,ins)
    return out
if __name__=='__main__':
    D='/mnt/user-data/uploads/Downloads/'
    for path,fj,o in((D+'d2r95032-filled.pe','/home/claude/iblis-dev/build/functions.json','A.pkl'),('/home/claude/work311/d2r91923.exe','/home/claude/iblis-nw/build/functions.json','B.pkl')):
        im,F,sec=load(path,fj); r=scan(im,F,sec); pickle.dump((r,F,sec),open(o,'wb')); print(o,len(r),sum(v[0] for v in r.values()),flush=True)
