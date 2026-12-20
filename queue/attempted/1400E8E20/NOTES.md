
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:46:01

Toggles roster relation flags between the local player (sub_140073B10(g_141EBE5EC)->+8, default -1) and a member (+0x48): D2_ASSERT(pMember), sub_140132EF0, bSet = (sub_140132FE0(...) == 0), link = sub_140132E90(...) (defined in-unit static noinline so r9 survives the call, as in the original), then link->nFlags (+4) |= or &= ~ the flags.
Remaining diff: rsi/rdi swapped (member in rsi, player id in edi in the original), and the original does the flag update as a memory or/and after testing bSet while MSVC hoists the load above the test.
