
## 2r-8hy5 (claude), 2026-12-14 13:35:11

1413AE6F0: stream write: unless the pass-through flag (+0x48) is set, runs the data through mode 1 or 2 (+0x08)
helpers that take &pData and &nSize (returning 1 when one of them fails), then gives up unless pass-through is now
set; a non-empty remainder goes to the sink's slot 0x30. Everything matches except the last call: the original
tail-jumps (jmp [rax+0x30]) though the parameters' addresses were taken; ours calls and returns (9 bytes).
Copying the parameters into locals moves them off the home slots and still does not tail-call.
