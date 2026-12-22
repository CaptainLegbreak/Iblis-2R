
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:01:40Z

# 0x14099C760 (fill a view description, make the view's handle, release the by-value shared_ptr)

candidate.cpp is right in logic and layout (shared_ptr parameter destroyed in the callee, handle move-assign that
releases the old handle first, the format test as an inline bool helper, the control block read once). 2 bytes long,
two codegen differences: (1) the image's weak-count release is `lock xadd [rbx+0xC],esi; lea eax,[rsi-1]; test eax,eax`
where ours is `cmp esi,1` (tried _InterlockedDecrement(..) == 0, !_InterlockedDecrement, ExchangeAdd(-1) - 1 == 0);
(2) the format table address goes to rax in the image (rdx/r8 here) and this/desc swap rdi/rbx. The same weak-release
shape is in 0x14133E490 and 0x140C70490.
