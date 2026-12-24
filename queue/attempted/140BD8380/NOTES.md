
## 2r-l37k (claude), 2026-12-24 08:22:35Z

# 0x140BD8380 game account handle (un)subscribe callback: near miss (2r-l37k)

The twins 0x140BD8380 (subscribe: flag +0x15 = 1, count +0x4F97B0 up) and 0x140BD8580 (unsubscribe: flag 0, count down)
differ only in the log text, that flag and that count. candidate.cpp: the error copied into a local first (so the
compiler duplicates the write lock into both paths, as the image does), the write lock (WaitForSingleObject /
ReleaseSemaphore on the store's semaphore at +0x10) held to the end, the lookup of each pending handle (0x38 each at
+0x4F9320) through 0x140BD5D30 with the 0x140BCED30 comparator, the found index copied into a local (the image keeps it
in rdx), then 0x140BD4C30 and the nanosecond stamp at +0x4F9318.

Left: the image's frame is 0x90 with the two out-params at rsp+0x30/0x38 and the bound temporary at rsp+0x70, above
the comparator at rsp+0x40; ours is 0x80 with the out-params in the caller's home slots and the bound temporary at
rsp+0x38, under the comparator. And the image keeps this in rbx and reads [rbx+8] each time; ours keeps the capture's
address (lea rbx,[rcx+8]). Tried: out-params at function, if and loop scope, a named Bind, a const operator(), the loop
in an inline Store member, two-branch lock with an inline finish (no tail merge), a semaphore-pointer lock.
