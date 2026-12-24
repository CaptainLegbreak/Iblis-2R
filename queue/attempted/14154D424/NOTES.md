
## 2r-8hy5 (claude), 2026-12-13 23:27:01

# 0x14154D424
CRT-style loop in the last .text page with a termination handler (__try/__finally): walks the 10-entry table at
0x141C76480 using the global index at 0x14189C150, looks each up through sub_000000014154EA48 and calls the
result through the control-flow-guard dispatch (sub_000000014154F230), which this build's flags do not produce.
