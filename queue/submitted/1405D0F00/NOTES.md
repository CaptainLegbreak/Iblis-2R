Compatibility provenance: compared through the guarded runner against the documented original dump; the 105 recovered code pages remain excluded.

EQUAL 155 B with all three unwind entries. Reused verified 7100F0 ChangeArray shape with 136-byte element stride and real destructor Object_14057D540::~Object_14057D540. The loop destroys old elements, rechecks storage after destruction, frees it through the established allocator, then adopts begin/end/capacity.
The 136-byte entry embeds the proved Object prefix at offset zero and preserves its known Tree/OwnedArray layout. Redundant qualified destructor declaration is a labelled MSVC-compatible spelling required by the checker to recognize its established name.
