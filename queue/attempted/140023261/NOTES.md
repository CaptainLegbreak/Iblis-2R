libvpx middleware blend kernel: 140023261 adds movq xmm1,[rdi]; pavgb xmm0,xmm1 before store while 140022BED stores only; sole callers middleware libvpx; skipped per middleware rule.
