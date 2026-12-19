# Matching result
EQUAL 264 bytes and 3 unwind entries using original image SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c via the coverage-enforcing original-image runner. No recovered-page bytes used.

Inferred segmented pool grow. Fields, 32-bit allocation arithmetic, two divisions for rounded block count, allocator slot and list publication follow the observed operations. No original source identity established. Explicit allocator function-pointer snapshot reproduces the actual indirect slot load/call rather than a different C++ virtual expression. Inline list insertion uses the real head subobject and retains its base register.

Non-original constructs are labelled: volatile-qualified block initialization enforces the observed store order; a compiler-only memory boundary after incrementing blocks prevents demand-field reloads from moving before that publication. No hardware instructions, fabricated fields, padding, arguments or callee accesses are added. Normal valid pool invariants (nonzero granularity/stride) are preserved without invented guards.

Flat baseline 261 B; constructor + placement model 266 B; explicit allocator/list helper 264 B/40 differences; qualified initialization 264 B/6 differences. Qualified increment split its read/write and regressed size, rejected. Qualifying demand read was inert. Final compiler memory boundary resolves the six scheduling bytes; total 10 scratch compiles including initial two. No calls to additional marked functions, so no helper-parity claim is needed.
