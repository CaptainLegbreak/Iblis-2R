
## 2r-uct3 (claude), 2026-12-13 06:32:39

# 0x1413FA680

Protobuf message constructor; candidate.cpp is right except the scheduler sinks the nHasBits (+0x30) store below the two default-string stores. Original loads the default string, then stores +0x30, +0x38, +0x40. Tried a shared local, chained assignment and split int fields.
Released because the user paused matching chats.
