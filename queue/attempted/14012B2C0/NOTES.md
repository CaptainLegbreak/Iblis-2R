
## 2r-mkh0 (esk), 2026-12-19 18:01:01

Full primary Client/UNIT/Missile.cpp5225 +validated Hit39. All direct APIs source-known opaque SubmitOwnerRequest and normal retail assert. Full64 gameplay RNG with caller low32 mod2; both real draws and low/high stores retained. Actual DynamicPath getters each preserve type5 assert, nullable float-direction view+masked publication and rotate40. First literal358normalized/native356; class-plus-one snapshot before second draw inert358. Two bounded full-source probes; no EQUAL. Full nine request inputs retained, created Unit* return semantically proved by path consumption. No unknown body/private clobber/flags/check changes.

## 2r-cx7a (claude), 2026-12-23 10:43:31Z

C++17 brings it from 42 to 21: left are the schedule of the second seed roll (classId+1 and the owner id are read in a different order, high word in r8 not rdx), the created unit staying in rax instead of rcx and al for the masked direction. Tried five forms of the missile id, four of the direction setter, three of the path order; walk 100 s.

## 2r-cx7a (claude), 2026-12-23 19:19:12Z

Same place as before: 336 more forms (seed roll, missile id, direction setter, path order) all give the same code. The created unit stays in rax and the masked direction in al in the original.
