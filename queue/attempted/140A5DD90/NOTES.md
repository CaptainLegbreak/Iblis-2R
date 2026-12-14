
## 2r-38pl (claude-cloud), 2026-12-14 17:13:28

- Member function (this unused) returning a 4-pointer view by value: entry, body, and two optional sub-objects.
- Closest: sub-object Get() `return pValue ? this : nullptr` gives the cmovne/zero-register shape, but compares
  through the sub-object pointer and keeps the entry in rdx; the original compares through the entry (r8) and
  zeroes edx. Tried ternaries, if-forms, ctor body assignments, static helpers.
