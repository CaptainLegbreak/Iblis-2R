
## 2r-8hy5 (claude), 2026-12-22 19:32:42Z

# 14095C7A0 near miss: instruction order around the second interface call (6 lines)

Constructor over Base_1409574F0 (vtable g_1416748C0 stored by hand after the base ctor): for i in 0..2 makes a
handle through g_141C1C470 slot 0xE8 (context 0x1407EA880()+0x1E0, into +0x1C0[i], as 14095E860's InitHandle with an
int index) and binds it with slot 0xF8(handle, null, null, 1, list) where the list is a 4-pointer small vector
(capacity 0x8000000000000004, char buffer so the frame gets its cookie) holding settings(g_1418BE870)+0x70[i]->+0x38.
Left (work/14095C7A0/candidate.cpp): the original loads g_141C1C470 right after the first call and the resource
just before the handle; ours loads the service last. Fetching the service into a local first moves the resource load
up as well (ww3), building the list in the call or pushing inside the argument list is worse.

## 2r-cx7a (claude), 2026-12-23 10:25:28Z

equivalent filed; only the order of the second interface call's setup differs: the original loads the service (0x141C1C470) right after the first call and before the list is built, ours after the resource. As C++14 with Bind called on the global directly; C++17 puts the service first but moves the handle and the resource (24 against 11). Tried the list as a temporary with a constructor, built before the call, the service in a local before and after the list; walk 100 s.

## 2r-cx7a (claude), 2026-12-23 19:17:37Z

Only the order around the second interface call: the service is loaded before the list is built in the original, after the resource in ours. Tried the list as a temporary, a named list, helpers taking the handle and the resource, in C++14 and C++17; walk 200 s.
