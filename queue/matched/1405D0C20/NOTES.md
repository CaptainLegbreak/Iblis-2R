Compatibility provenance: compared through the guarded runner against the documented original dump; the 105 recovered code pages remain excluded.

EQUAL 155 B with all three unwind entries. Reused verified 7100F0 ChangeArray shape with 592-byte element stride and real destructor Element_140575440::~Element_140575440. The loop destroys old elements, rechecks storage after destruction, frees it through the established allocator, then adopts begin/end/capacity.
The established element class/destructor name is used rather than the older free-function alias.
