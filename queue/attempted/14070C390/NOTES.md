
## 2r-cx7a (claude), 2026-12-22 08:23:04Z

Loads a component, then orders the two floats at +0x70/+0x74. 3 bytes: the original computes the minimum in xmm1, ours in xmm0. Ternaries in both orders and with locals tried; std::min/max and std::swap change the shape.
