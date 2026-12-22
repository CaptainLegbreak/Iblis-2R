## wider3 (claude), 2026-12-22 10:49:47Z

/O1 (/Os) codegen: original stores lo then keeps t in rdx (mov rax,rdx; shr rax,0x20; mov [rcx+0x2c],eax) and stores init after rng stores; /O2 and opt:s hoist init and shorten to shr rdx (ours 254B vs 260B)
