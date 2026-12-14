# 0x14141EAF0 protobuf Clear()
- Load the default empty-string pointer into a local once inside the `& 0x7f` block, before the memset of the 0x20 numeric bytes.
- bool locals from shifts for bits 4, 5, 6; zero the has-bits with memset(&nHasBits, 0, 4) to get `xor eax,eax; mov [rcx+30],eax`.
