
## 2r-8hy5 (claude), 2026-12-22 08:37:10Z

# 140642C30 — scroll position (0..1) along one axis (inverse of 140642A40)

Best: 239 vs 243 (scripts: 6b23f0.py, GetRect = static noinline copy of 1405F8000 as in matched 1406430A0).
Logic matches: content size = child->sub_1405F8050().size; view rect = inherit ? GetRect(parent) : own rect;
horizontal: size.x > view.x ? -(child inherit ? 0 : child->rect.x) / (size.x - view.x) : 0; vertical: same with
the child's local rect copied (16-byte copy or a zero origin) and its y.
Remaining: the image reads the content size from the call's stack temp and the view size as two dwords; ours
keeps the returned pointer in r8 and loads the view size as one qword (+ shr).
