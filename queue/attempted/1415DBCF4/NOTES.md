
## 2r-8hy5 (claude), 2026-12-13 23:27:01

# 0x1415DBCF4
CRT-style loop in the last .text page with a termination handler (__try/__finally): walks the 10-entry table at
0x141D65680 using the global index at 0x14198B150, looks each up through sub_00000001415DCA60 and calls the
result through the control-flow-guard dispatch (sub_00000001415DD268), which this build's flags do not produce.
