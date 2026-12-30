
## 2r-l38k (claude), 2026-12-30 20:40:31Z

Lane 38b: 1 byte longer than the original, near source in docs/handoff/lane38b/140783E50.near.cpp. The only difference is in
the release of the temporary reference: ours loads the free hook into r8, the original into rax. About 150 spellings of the
destructor, the Add helper and the holder of the result tried; a one-member struct as the holder gives rax for both loads.
Callee definitions kept in the unit as noinline and the reference to the parameter (Owner8) are needed for the frame.
