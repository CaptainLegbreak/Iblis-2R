
## 2r-m2zg (claude), 2026-12-22 19:38:14Z

# 0x141121AE0
12 bytes, all one register swap: the original has the owner (then the added message) in rdi and the request (then its invitation) in rsi; ours the
other way round. Tried: C++17 order, operator= and CopyFrom, the invitation read before or after, inline helpers with values and references, one-member
structs around each of the owner, request, invitation, list, result and callback in every combination, the callback's object in a local, automut depth 2.
