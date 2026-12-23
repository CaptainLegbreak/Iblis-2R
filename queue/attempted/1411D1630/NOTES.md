
## 2r-l27b (claude), 2026-12-23 10:17:32Z

bgs::protocol::friends::v2::client::SendInvitationTarget. Everything is equal except the default string pointer (0x141DEAF58): the original loads it into rbx at the top of the
loop (0x40, and again after 0x140A6B080) and before the test of each oneof case, the draft reads it where it is used. Tried without effect: internal linkage for it (IBLIS_LOCAL),
noalias or a body in the unit for 0x140A93B50, reading it first in the getters.
