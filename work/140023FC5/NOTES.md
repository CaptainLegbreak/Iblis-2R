libvpx middleware blend kernel: 140023FC5 adds movq xmm1,[rdi]; pavgb xmm0,xmm1 before store while 1400238FD stores only; sole callers middleware libvpx; skipped per middleware rule.
