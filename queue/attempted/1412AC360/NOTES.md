
## 2r-8hy5 (claude), 2026-12-14 00:44:25

# 0x1412AC360
Protobuf _InternalSerialize: field 1 string (has-bit 1) through sub_140711FE0(1, value, target), field 2
message (has-bit 2, default instance from g_141E104C0) through sub_141282760, then the unknown-fields tail
call. The original passes no stream: the link-time optimizer dropped that argument (rcx is left unset for
sub_141282760), which a single-unit compile cannot reproduce. Same family as the other LTCG releases.
