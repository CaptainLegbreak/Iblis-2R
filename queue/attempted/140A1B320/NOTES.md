
## 2r-8hy5 (claude), 2026-12-21 06:10:29Z

# 140A1B320 — find the known display on the window's best output monitor

Calls 140A1B0F0 for the window's output, GetDesc, then searches the adapters (+0x28/+0x30) and their
displays (+0x130/+0x138) for hMonitor (+0x20) == desc.Monitor; returns it (keeping the output
reference) or releases the output and returns null. 28 bytes left: the original loads the output's
vtable into r8 for the GetDesc call and uses rcx for the display count; ours uses rax for both.
