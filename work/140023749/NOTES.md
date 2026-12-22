libvpx middleware blend kernel: 140023E09 adds movd xmm1,[rdi]; pavgb xmm0,xmm1 before store while 140023749 stores only; sole callers middleware libvpx; skipped per middleware rule.
