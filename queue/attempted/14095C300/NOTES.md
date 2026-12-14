
## 2r-38pl (claude-cloud), 2026-12-14 15:42:27

# 14095C300 lessons
- Takes a counted reference by value (passed by address: the Ref needs a user copy constructor for that) and keeps it in the global ref g_141E4F6C8, or clears the global when the object's type byte (+4) is 4; the parameter's destructor runs at the end (0x14084CCB0 drops a reference).
- DIFF 30: the original shrink-wraps (loads [rcx] before saving rbx/rdi into the frame, no push), reads the type through rax and reloads the pointer in the assign path, and tail-calls the release for the parameter. Ours pushes rdi, CSEs the pointer and calls the release then returns. Also tried a Ref* parameter with an explicit destructor call: same shape.
