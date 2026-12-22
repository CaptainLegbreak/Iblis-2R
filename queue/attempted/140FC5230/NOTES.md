
## 2r-9ydx (claude), 2026-12-22 09:06:21Z

# 0x0000000140FC5230

Same code but for the prologue: the original saves rbx and rbp in the homes of rcx and r8 and pushes rsi and rdi, ours finds
four free home slots and saves all four there (340 bytes against 326). So rdx's and r9's homes are taken in the original,
most likely by two locals whose stores are gone. Tried: the reference returned by value, by reference, through an
out-pointer, passed by value, wrapped in holder classes; assigned instead of constructed.
