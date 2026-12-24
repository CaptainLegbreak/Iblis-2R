"""Pairs functions of two PE images by their code with addresses masked, then by the call graph of what is paired."""
import pefile,struct,sys,hashlib,collections,json,pickle,capstone
def load(f):
    p=pefile.PE(f,fast_load=True); im=p.get_memory_mapped_image(max_virtual_address=0x10000000)
    s=[x for x in p.sections if x.Name.startswith(b'.pdata')][0]; fn={}
    for i in range(s.VirtualAddress,s.VirtualAddress+s.Misc_VirtualSize-11,12):
        a,b,u=struct.unpack_from('<III',im,i)
        if a and b>a and u+4<=len(im) and not(u&1) and not (im[u]>>3)&4: fn[a]=b
    t=[x for x in p.sections if x.Name.startswith(b'.text')][0]
    return im,fn,(t.VirtualAddress,t.VirtualAddress+t.Misc_VirtualSize)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
def norm(im,a,b,size):
    c=bytearray(im[a:b]); refs=[]; off=0
    for x in md.disasm(bytes(im[a:b]),a):
        o=x.address-a
        if x.disp_offset and x.disp_size==4 and (im[x.address+x.modrm_offset]&0xC7)==5:
            t=(x.address+x.size+struct.unpack_from('<i',im,x.address+x.disp_offset)[0]); refs.append((o,'m',t)); c[o+x.disp_offset:o+x.disp_offset+4]=b'\0'*4
        elif x.imm_offset and x.imm_size==4 and x.bytes[0] in(0xE8,0xE9) or (x.bytes[0]==0x0F and 0x80<=x.bytes[1]<0x90):
            t=x.operands[0].imm
            if not a<=t<b: refs.append((o,'c',t)); k=x.size-4; c[o+k:o+x.size]=b'\0'*4
        off=o+x.size
    return hashlib.sha1(c).hexdigest(),refs,off==b-a
def table(f,out):
    im,fn,t=load(f); r={}
    for a,b in fn.items():
        if b-a<200000: h,refs,ok=norm(im,a,b,0); r[a]=(b-a,h,refs)
    pickle.dump((r,t),open(out,'wb')); print(f,len(r))
if __name__=='__main__': table(sys.argv[1],sys.argv[2])
