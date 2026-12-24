
## 2r-7a4c (claude), 2026-12-12 06:17:20

# 0x140B3A220

Tail call to an unnamed import slot: the handle at +8 of the first argument, the second and third arguments passed
through, and a fourth argument of 0. The shape fits more than one Windows API (for example GetOverlappedResult with
bWait FALSE, or SetFilePointerEx with FILE_BEGIN), so I did not name the slot. Name it once a caller or the Codex
body shows which API this is; the candidate then is a one-line `extern "C" __declspec(dllimport)` forwarder.
