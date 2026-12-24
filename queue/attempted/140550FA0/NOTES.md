
## 2r-l32k (claude), 2026-12-24 03:41:59Z

Tuple of 140 pointers, the level above the solved 0x140560F40 (138). The source is that one with two more references and is right in
content; only the frame differs: ours takes rbp as a frame pointer (`lea rbp,[r11+78h]`, 206 bytes shorter), the image reads everything
through rsp, as all the smaller levels do.

The compiler switches to rbp by a count of its own. With this source: 138 references or fewer rsp, 139 or more rbp. With a tag that isn't
read from the parameter (`ExactArgs()` in the outer call, which drops `mov [rsp+10h], dl`): rsp up to 142, rbp from 144. So the count is only a
notch too high here. Nothing moved it with the tag kept: empty loops, noexcept, noalias, C++14, members set in the body, members wrapped in
a class, the tag by reference, const, as bool, as an array, a lambda around it, and the default forms of _Exact_args_t.
An idea is needed for how the original counted fewer uses (or weighed them less, being profile-guided); rewording won't do it.
