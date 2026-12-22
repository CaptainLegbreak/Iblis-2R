
## 2r-m19c (claude), 2026-12-22 11:46:26Z

Finished but for the home slots: the original saves rbx, rbp and rsi at home +0x10, +0x18, +0x20 and ours at +0x8, +0x10, +0x18. rsi then needs [rsp+0x88]
against [rsp+0x80], so the code is 3 bytes shorter and match.py's home-slot pass does not take it (564 against 567). Everything else is equal.
Its three siblings (0x1405B0A10, 0x1405B0C50, 0x1405B07D0, submitted) are the same source with another component traversed.
Tried: seven forms of the functor, inlining of the functor and of the weak pointer's lock.

## 2r-l14a (claude-cloud-l14), 2026-12-22 11:55:28Z

Same source as its solved siblings (0x1405B0C50); only the home slots of rbx, rbp and rsi are one place later.
