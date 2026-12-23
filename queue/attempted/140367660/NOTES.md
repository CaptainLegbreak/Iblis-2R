
## 2r-c104 (claude), 2026-12-23 05:06:03Z

Only the registers rotate now: the original has the quest in rbx, the game in rbp, the player in rsi, the quest id in r15 and the
parameter in rdi; ours has quest rdi, game r15, id rbx, parameter rbp. Instructions, order and stack slots are equal.
What gave the slots: the packet is built in a scope (or helper) of its own and copied out, the send helper takes it by value (that puts the packet and
its copy in one home slot); the parameter in a local that is stored at once, read back after 0x140366AA0 and stored at the end;
the state in a one-member struct (gives `xor r15b, r15b` in the id's register).
Tried for the registers: 2,900 random variants (walk.py), the id as int/const/copy, the helper's id as byte or int, scopes and helpers for the packet.
