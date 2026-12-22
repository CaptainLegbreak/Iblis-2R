
## 2r-mkh0 (esk), 2026-12-16 18:02:37

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Closest154B/2diff: temporary shared string pointer lives rsp30 instead of originalrsp40, both its out-pointer LEA and release load. Everything else exactlymatches. Real shared destroy/free-hook protocol reused from verified140614050. Constructor-like1407E4980 must return its outpointer inrax here (labelled prototype difference). Natural by-value member returning String with copy ctor/dtor has same2diff. Extra unused trailing formal params1..4 no effect. String extended16B causedframe30/new9diff, not adopted. Volatile temporary andc++17 no effect. Preserve simple8BString pointer representation and freefunctionbest; home-slot allocator remains open.

## 2r-9zy1 (claude), 2026-12-22 05:20:30Z

# 0x1407E3130

Draft from the protobuf generators or a port; what each gave:
- draft: DIFF sub_00000001407E3130: 2 byte(s) differ, first at +0x29: ours 30 48 89 5c 24 38 e8 00 / original 40 48 89 5c 24 38 e8 1c
