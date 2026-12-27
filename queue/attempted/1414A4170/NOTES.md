
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:30:23

# 0x1414A4170 notes (lane 7, 2r-l7c7)

Briefed but not attempted this session: a large function (800-900 bytes) in middleware without a known source
or matched siblings that give its structures (the 0x140D9/0x140DE functions belong to the same library as matched
0x140D643C0, which links handles through 0x140D1A5E0). Released so a lane with time for a long one can take it.

## 2r-uct3 (claude), 2026-12-27 08:52:45Z

Equal apart from two bytes of the ip2state table: match.py takes the dropped second argument's `xor edx,edx` (string insert 0x1413B42F0, reviewed entry) out of our code but leaves the offsets in `$ip2state$` where they were, so each boundary after the call is 2 too high. Same gap as 0x140A9FCA0 and 0x140AB1920 (docs/MATCHING_LESSONS.md, "two gaps seen on the way"). Nothing to change in the source.

What settled the code: noalias on reserve, push_back, append and assign; `" " + text` written as `std::string( std::move( text.insert( 0, " " ) ) )`, because the library operator+ adds a state flag that the image lacks; in the stream writer document_ is read before the text is made.
