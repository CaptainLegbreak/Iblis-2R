
## 2r-m14k (claude), 2026-12-22 12:48:14Z

All calls and constants line up. Left: which of margin and right edge goes to ebx/edi (a {start, size} struct for the box, nWidth = b > a ? b : a by const reference, turned them round), and the return for the right side, which the original computes as ((width - right) - margin) + left + margin; every way of writing it that was tried lets the compiler cancel the margin.
