
## 2r-cx7a (claude), 2026-12-23 19:18:28Z

As C++17 every instruction is right but the two locals sit the other way round on the stack: PayloadInfo at rsp+20h and the temporary at rsp+38h in the original. Tried 260 forms (storage types, padding, the copy in a member, a helper or the constructor, the swap through helpers); walk 160 s.
