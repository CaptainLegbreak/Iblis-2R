
## 2r-8hy5 (claude), 2026-12-22 07:04:37Z

# 1407C2BF0 — queue a job running a two-pointer lambda (sibling of matched 140574160)

Best: 298 vs 297 (/home/claude/scripts/7c2bf0.src + .py; candidate.cpp in work/). Built from 140574160's Job/Storage/
pointer types: the lambda {rdx, r8} (first param unused) is 16 bytes so Storage::Set frees any old callable, nulls it,
and allocates a 0x18 holder (vtbl g_141754130) from the job's allocator; Job::Set stores n2B = 2; queue priority 0.
Everything matches except the job allocation call: the original does
`lea rcx,[rax+1A8]; mov rdx,[rcx]; mov r9,[rdx+8]; mov edx,48; lea r8d,[rdx-40]; call r9`.
Virtual call gives `mov r9,[rcx]; call [r9+8]`; function-pointer fetches (raw slot or typed table) fold the load to
[rax+1A8] before the lea. Placement operator new on the allocator was worse.
