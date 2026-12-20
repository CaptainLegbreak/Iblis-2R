
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:15:55

# 0x141533010 (constructor: two proxied containers, two strings, flags word)

Uses __CxxFrameHandler4 (C++ EH), which the project flags do not enable, per AGENTS.md: released for that reason. candidate.cpp has the layout and is 2 bytes short (the EH version spills this to its home slot and keeps the member stores in order).

Layout: two 0x28-byte containers at +0 and +0x28, each zeroed then given a freshly allocated 16-byte container proxy {container, first iterator} from sub_1407C3B00 (MSVC checked-iterator proxy); MSVC strings at +0x50 and +0x98 set empty (size 0, capacity 15, buf[0]=0); a 16-bit field at +0xB8 set to 1.
