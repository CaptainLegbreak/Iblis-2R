
## 2r-7a4c (claude), 2026-12-22 10:03:10Z

# 0x14143C730 notes

candidate.cpp has the right logic, frame and call sequence; 228 vs 225 bytes.
The only difference is register choice while building the request: the original keeps
the stream pointer in rcx up to the call (reads of +0x68/+0x70/+0x80 go through rcx,
using rdx/r8/rax), while ours reuses rcx as a temporary and then reloads it from rbx.
Tried: a request constructor, a member-function form. Same result each time.
