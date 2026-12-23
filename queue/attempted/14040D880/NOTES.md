
## 2r-l26c (claude), 2026-12-23 20:32:44Z

## 2r-l26c, Dec 23
About eight instructions off: the image saves r14 and never uses it and keeps the NPC id in r15 (a variable that was optimised away). The test for a missing pQuestData stands
after the two message fields are read. Also needs the stand-in for stack arguments (0x14036AF70, arguments 6 and 7).
