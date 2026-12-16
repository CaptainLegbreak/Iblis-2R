# 14057EB70 lessons
- Handle array destroy: each 16-byte handle gets its vtable word from the .rdata pointer at 0x141658B80, then its counted ref is released and cleared; storage freed when capacity >= 0.
- With the release inline in the handle, MSVC loaded the ref before the vtable store; moving the release into a separate Ref member with its own inline Reset() kept the original order.
- 0x140642DF0 needs the same `// iblis: differs` line as 14063F490 (takes the shared object in rcx).
