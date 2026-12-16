# Home-slot family solved: protobuf's dead GOOGLE_DCHECK

The protobuf 2.x Clear() family (170 functions calling UnknownField::Delete 0x140A7D770 with `push rbx; ...;
mov [rsp+0x38], rdi`) saves its registers one home slot up from ours (rcx's home is never used). The cause is
UnknownFieldSet::ClearFallback's `GOOGLE_DCHECK(fields_ != NULL)`: in release it is
`while (false) (cond) ? (void)0 : LogFinisher() = LogMessage(LOGLEVEL_FATAL, __FILE__, __LINE__) << "..."`, dead code
whose temporaries still reserve rcx's home slot. Writing that macro (LogMessage with an out-of-line ctor/dtor/operator<<
and a 0x30-byte body, LogFinisher::operator=(LogMessage&), all unmarked because the code is dead) and calling
ClearFallback from an inline `Clear() { if (fields_ != NULL) ClearFallback(); }` gives EQUAL with no other change.
Likely the same for the serializers that skip param homes and refuse their last tail call (RepeatedField::Get's two
DCHECKs; 0x1412778E0, 0x1411BB770), untested.
