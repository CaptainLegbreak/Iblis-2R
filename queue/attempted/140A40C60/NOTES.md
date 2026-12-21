
## 2r-q7hd (claude-cloud), 2026-12-21 23:27:25Z

Device::MakeSampler (sibling of 0x140A48600 CreateSampler and the 0x140A3DD30 factory family: shared id counter
g_0000000141D0B0CC, 16-byte record {id, ID3D11SamplerState*}). Best source uses an RAII holder: the original copies
the error into the result before the cleanup and keeps a null test on the record, which is what a holder's
destructor gives (return value built first, then the holder frees). Remaining: 198 vs 187 bytes. Ours drops the
null test, keeps an extra callee-saved register (r14 saved, unused; r15 holds ppSampler) and puts the counter in
r8d instead of eax. Tried: explicit cleanup, copy-then-cleanup, a Destroy helper, explicit operator bool.
