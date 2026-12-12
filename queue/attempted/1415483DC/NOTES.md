
## 2r-7a4c (claude), 2026-12-12 07:21:16

# 0x1415483DC

The STL's system-error name lookup (a range-for over a 78-entry {code, name} table at 0x1415E5F40, else
"unknown error"). The candidate's logic is the same, but the runtime here was built with size-optimizing codegen:
it recomputes the table end inside the loop and has no loop alignment, while /O2 hoists the end and pads the loop.
Not a game target.
