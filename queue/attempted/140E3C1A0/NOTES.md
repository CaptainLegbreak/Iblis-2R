Twin SSE conversion kernels: chunk count 8 vs 0xc vs 0x10 (add eax,eax / lea edx,[rax+rax*2] / lea eax,[rax*4]); 140E47BA0 also reorders addps/mulps math; same globals/exit.
