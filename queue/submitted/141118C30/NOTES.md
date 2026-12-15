# 0x141118C30

Non-deleting destructor of a generated message that embeds another message at +0x28. The embedded message deletes its two owned submessages (+0x20, +0x28) unless it is the default instance, then destroys +0x38 and its metadata; then the outer message destroys its metadata. The embedded vtable store had to be written once per branch (as in 0x140738EE0) so the compiler schedules it after the default-instance compare.
