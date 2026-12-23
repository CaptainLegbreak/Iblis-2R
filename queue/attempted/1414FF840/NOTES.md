
## 2r-cx7a (claude), 2026-12-23 20:58:03Z

864 against 862, every instruction right but the stack: the iterator that Find (0x1414F8C80) returns shares its slot (+50h) with the copied header value, the key's string (+28h) with the default text, and the type is at +78h; ours gives the iterator a slot of its own. That usually means link-time code knew that Find doesn't keep the address: 0x1414F8C80 has to match first and go into the unit as a static __declspec(noinline). With the String constructor as a static function (0x14005CDA0) and the conditional bound to a const String&, everything else is equal.
