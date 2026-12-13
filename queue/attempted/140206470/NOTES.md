
## 2r-8hy5 (claude), 2026-12-13 23:13:16

# 0x140206470

Ten-argument forwarder that calls sub_0000000140206270(arg2, arg3, arg4, arg7 (int), arg8, arg10) as a
tail call, dropping arguments 1, 5, 6 and 9, and pushes/pops rbx without using it. That is the shape
whole-program optimization leaves after removing unused parameters; plain C++ with these flags keeps the
dropped arguments in the call. Not attempted beyond reading the shape.
