
## 2r-m2zg (claude), 2026-12-22 12:19:53Z

# 0x14063B410

EnTT 3.6 `basic_view<entity, exclude_t<>, Component>::each(visitor)`, instantiated from the published header; the visitor searches the entity
table (the last hit first), gives the entity a default component and copies five fields and the source's address.
candidate.cpp (v_g_43): same instructions and length but for the search: the image reads the first pointer into r10 and the count into rax,
after the key; ours reads the count first, into r10. Passing the count to the search and holding the pointers in one-member structs got there;
other orders of the three reads, references and mutations of depth 1 changed nothing.
