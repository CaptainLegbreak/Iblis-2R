# 1407C1440 lessons
- Spin lock at queue+0x10 (same pattern as 1407C1820), three list heads at +0x18 scanned from the last one down.
- Writing the scan inline with break left a re-test of the index after the loop; moving it into an inline helper that returns the busy list (or null) let MSVC thread the jumps and matched.
- sub_1407C1620's first argument is the busy list head, not the owner (rcx is not reloaded before the call).
