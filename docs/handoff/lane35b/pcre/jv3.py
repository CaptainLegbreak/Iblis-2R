def V(t):
    a='''	compiler->buf = (struct sljit_memory_fragment*)SLJIT_MALLOC(BUF_SIZE, allocator_data);
	compiler->abuf = (struct sljit_memory_fragment*)SLJIT_MALLOC(ABUF_SIZE, allocator_data);
'''; assert a in t
    k=t.index(a); e=t.index('	compiler->scratches = -1;',k); R=t[k+len(a):e]
    o=[]
    for q in ('','__restrict '):
        n=a.replace('compiler->buf = ','buf = ').replace('ABUF_SIZE, allocator_data);','ABUF_SIZE, allocator_data);\n	compiler->abuf = abuf;').replace(' BUF_SIZE',' BUF_SIZE').replace('(BUF_SIZE, allocator_data);','(BUF_SIZE, allocator_data);\n	compiler->buf = buf;').replace('compiler->abuf = (','abuf = (')
        d='	struct sljit_memory_fragment * %sbuf;\n	struct sljit_memory_fragment * %sabuf;\n'%(q,q)
        u=t[:k]+'{\n'+d+n+R.replace('compiler->buf','buf').replace('compiler->abuf','abuf')+'}\n'+t[e:]
        o.append(('both'+q,u))
        n2=a.replace('compiler->buf = ','buf = compiler->buf = ')
        o.append(('buf'+q,t[:k]+'{\n	struct sljit_memory_fragment * %sbuf;\n'%q+n2+R.replace('compiler->buf','buf')+'}\n'+t[e:]))
    return o
