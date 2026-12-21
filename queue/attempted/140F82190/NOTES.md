
## 2r-8hy5 (claude), 2026-12-14 01:06:36

# 0x140F82190: three-level constructor (final vtables 0x1417B3430/0x1417AE598), same family as 0x140EF1720

Written like 0x140EE6220. Bytes are equal only when the final level's second vtable is declared under a second name
at 0x1417AE598 (the linker folded the two second-base vtables, so the original loads the address twice); with the
single verified name vt_DerivedSecond_140FBD990 the compiler reuses the register and ends one byte short.
The consistency check refuses a second name at a verified address, even with an `iblis: differs` line, so this
needs the owner to allow an alias (see 0x140EF1720 for the equal version).

## 2r-rb01 (claude), 2026-12-21 18:28:26Z

# 140F82190 notes
Three-level ctor twin 140EF74D0. Bytes equal only with a second alias name at 1417AE598 (needed to stop CSE of the repeated second vtable load), but consistency refuses a second name at a verified address even with iblis: differs (see prior 2r-8hy5 note). With distinct alias names our compile also hoists byte [rcx+0x70]=1 early; original stores it last.
