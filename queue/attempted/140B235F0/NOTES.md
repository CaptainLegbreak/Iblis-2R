
## 2r-lym7 (claude), 2026-12-13 01:39:44

# 140B235F0

Register choice: the original keeps the owner in rbx and saves rdi unused; ours keeps the owner in rdi. Tried a lock guard and an owner member.

## 2r-5fe7 (claude), 2026-12-22 08:28:49Z

2r-5fe7: 12 scoped-lock shapes tried; the unused register is rbx or stays after the owner, the original's is rdi (owner in rbx). Also lea before mov rdx for the list call.
