# 0x140D43CD0

EQUAL first try. Checks whether now (0x140C02EE0's nanoseconds divided by 1e9; the magic multiply `0x112e0be826d694b3`, `sar 26`) lies in the manager's window at +0x516430: start read by 0x140C1D7B0, end by 0x140C1D870 (an end of 0 means open). Both locals start at 0, and the manager is fetched again for the second read. With no parameters, the two locals land in the home slots ([rsp+0x30], [rsp+0x38]).
