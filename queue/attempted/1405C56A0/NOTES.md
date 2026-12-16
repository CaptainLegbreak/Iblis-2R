
## 2r-l9k4 (claude), 2026-12-16 15:07:04

# 0x1405C56A0 — erase(remove(...)) of {callback 0x1405C5740, context} from a 16-byte vector

Same family as 0x1408B8740 / 0x1408BBF80 (see their NOTES.md), with the context taken
as the second parameter. candidate.cpp (std::remove shape: inline Find/Remove/Erase with
an `operator==` and a `{ callback, pContext }` value) matches everything except the
register for the callback address: ours `lea r9`, the image `lea rcx` (the match tool
then reports a bogus target for the 7-byte lea). Context in r8 matches.

Also tried: remove_if with a predicate taking the context, member function on the owner.
Three functions now share this one register-choice residue; a source form that makes
MSVC pick rcx for the hoisted constant would likely clear all three.
