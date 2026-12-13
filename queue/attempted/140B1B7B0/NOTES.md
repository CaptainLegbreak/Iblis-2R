
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:59:26

# 0x140B1B7B0 (lane 4)
Red-black tree node link (node: parent 0, left 8, right 0x10, red byte 0x18; tree: root 0, leftmost 8, rightmost 0x10, size 0x20),
then rebalance via 0x1400BD060(tree, node); returns the node. Logic in best.cpp matches.
Best: 102 vs 117. The original keeps the node in r11 across the call to 0x1400BD060 (a volatile register: LTCG knows that callee
leaves r11 alone), so it has no push rbx, uses sub rsp,0x28 and duplicates the call in both branches. Our compile can't see the callee.
