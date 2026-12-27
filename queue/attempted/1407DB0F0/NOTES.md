
## 2r-uct3 (claude), 2026-12-27 07:33:31Z

Only two things differ (392 bytes, tables equal): the home slots (original: reader at rsp+40, code at rsp+48, rbp kept at rsp+50;
ours has rbp at +40 and the two locals after it), and r8d against edx for n14 in the second element access.
The accessor returns its small reader by value, with every enum case listed and `default: __assume(0)`. The Debug pair table names the wrong
sibling (142B704C0 is the counting lambda).
Tried without effect: named results, copy constructors, thunk against direct member, by-value and by-reference closures, copied reader before and
after the stores, noalias on Find, swapped compares, named index, split null test; 1700 permuter steps.
