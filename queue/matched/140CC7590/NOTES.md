# 0x140CC7590

Widget update: when it is one of the two tracked widgets (UI group +0x178/+0x190), rebuilds its text with 0x140CC7660 (member returning a string by value) and moves it into +0x88; then refreshes every visible child when itself visible. Matches; the temporary has to go straight into an inline assign so it is read via rax.
