
## 2r-m2zg (claude), 2026-12-22 12:20:15Z

# 0x1405BD5D0

EnTT 3.6 `basic_view<entity, exclude_t<>, Component>::each(visitor)`, instantiated from the published header; the sibling 0x1405BD230 matches
with the same source. Here 0x14057D790 is both the copy and the move, and nothing is destroyed. Left: the image keeps the component's base in
rsi (`lea rdx,[rsi-0D8h]` at the copy), ours spills the finished address, and `mov rdx, rax` stands before the branch in the image.
Tried: a move of its own, an empty destructor, noalias on the copy and the growth, const and non-const component, emplace_back.
