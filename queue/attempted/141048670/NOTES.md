
## 2r-uct3 (claude), 2026-12-19 20:56:11

Mirror of 0x141048710: copies nRows pixels between two surfaces of the same pixel format; here the destination step comes from g_1415EA3A8/g_1415EA990 (wide table when bit 7 of the destination format is set) and the source step is an argument.
Same blocker as the sibling: the original pushes rbx in the prologue while our build shrink-wraps rbx into the home area with sub rsp,8, which also shifts register choices; body logic is identical.
