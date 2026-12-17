
## 2r-mkh0 (esk), 2026-12-16 17:44:45

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Closest154B after supported two assert-message-argument removals,2diff. Both diffs are short jump displacements: the two identical assertion cold blocks are in the opposite order (ours group assertion first,row second; original row first,group second). Main calculation/prologue/cookie/stack pointer array all match. Tried separate GetRow helper; GetGroup helper; both nested helpers; explicit goto group failure; outer positive group if with fail at end; C++17; <=2 assertion conditions (6diff); signed parameters with explicit unsigned comparisons/indexes (6diff). Nothing moved cold blocks. Keep simple original two asserts and unsigned indices as best.
