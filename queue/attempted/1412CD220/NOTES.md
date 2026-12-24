
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:22:50

# 0x1412CD220 (lane 2r-s48u)

MSVC STL std::basic_ios::clear(state) built with exceptions off: state |= badbit when rdbuf is null, & 0x17,
store, & exception mask, pick "ios_base::badbit/failbit/eofbit set", build the error code (1412C71E0, hidden return
at rsp+0x20) and the failure (1412C7280 at rsp+0x30), then hand it to the fatal handler 140751460.
candidate.cpp has the same flow. Retail loads the message into rdx before calling 1412C71E0 and still uses rdx
afterwards as the second argument of 1412C7280 (LTCG knows 1412C71E0 leaves rdx alone); our build must keep it in
rbx (push/save), which costs the extra bytes. Library code (libcpmt inline); not matchable without LTCG.
