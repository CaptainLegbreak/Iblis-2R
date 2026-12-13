
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:22:50

# 0x141358570 (lane 2r-s48u)

MSVC STL std::basic_ios::clear(state) built with exceptions off: state |= badbit when rdbuf is null, & 0x17,
store, & exception mask, pick "ios_base::badbit/failbit/eofbit set", build the error code (141352880, hidden return
at rsp+0x20) and the failure (141352920 at rsp+0x30), then hand it to the fatal handler 1407C1FA0.
candidate.cpp has the same flow. Retail loads the message into rdx before calling 141352880 and still uses rdx
afterwards as the second argument of 141352920 (LTCG knows 141352880 leaves rdx alone); our build must keep it in
rbx (push/save), which costs the extra bytes. Library code (libcpmt inline); not matchable without LTCG.
