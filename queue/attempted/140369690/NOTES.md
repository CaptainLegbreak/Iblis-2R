
## 2r-8osc (claude), 2026-12-23 03:07:12Z

Chat 2r-8osc. Makes an item by code in the player's inventory or on the ground beside him (Quests.cpp). Everything else is equal: registers, frame, slots.
0x14032D130 has 11 parameters (D2MOO); its arguments 6, 8, 9, 10 are now in build/ltcg_dropped_args.json. Without them the frame falls from 0x88 to 0x78, and
every [rsp+0x80..] of the save slots gets a one-byte displacement.
What settled the registers: the coordinates by value from UNITS_GetCoords (8-byte copy for static paths), nX/nY read into ints before UNITS_GetRoom and raised after it,
`!pGame->bExpansion ? 1 : 3`, PlaceItem as an inline function with the guid from UNITS_GetGUID, the inventory pointer in a local.
Tried for the load order: constructor by value, by reference, from the path, swapped helper, accessors, C++17, asmclimb (770 rewrites, two sources).
