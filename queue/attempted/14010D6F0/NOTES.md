
## 2r-pty9 (claude), 2026-12-20 01:12:28

# 0x14010D6F0 remove a group: global list, members' watcher lists, member nodes, detach, mark inactive

Best source (candidate.cpp) is 316 bytes against 330. All calls and stores are there in order.

What still differs:
- After the find loop over the global group array (0x141E122A0, count 0x141E122A8) the original re-tests
  `it != end` at a shared join; ours threads the found and not-found exits straight to their targets.
  A separate find helper did not change it.
- In the member-node removal (the inlined unlink with an assert on the node), the original keeps the
  `D2_ASSERT(node)` test at the top of each pass; ours proves it away. The not-found exit goes back to
  re-reading the head in both.
