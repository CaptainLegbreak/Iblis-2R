
## 2r-8hpw (claude), 2026-12-12 22:01:35

# C++ exception handling funclet, not a target

The body takes the parent frame in rdx (`mov rbp,rdx`), works on the parent's locals through rbp, and ends with
`_CxxThrowException` and a nop: a catch or unwind funclet that the compiler split off a function using C++
exceptions. The flags do not enable exception handling, so it cannot be produced on its own; it goes with its
parent function's handler (__CxxFrameHandler).
