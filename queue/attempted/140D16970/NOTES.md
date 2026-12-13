
## 2r-uct3 (claude), 2026-12-13 00:38:30

# 0x140D16970

Parallel-for job body: copies a 32-byte range {index, context, pending counter, count} from the job, calls 0x140D15BF0(context, index*count, index*count+count), atomically decrements the pending counter, returns true. Candidate is correct in shape.

Blocked by LTCG: the original keeps the copied second half in xmm2 across the call and reads the counter pointer from xmm2 afterwards (xmm2 is volatile in the normal x64 convention), which only link-time code generation allows. A normal compile reloads it from the stack.
