// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141F2E780
// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140736280
namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

// WireFormatLite::ReadRepeatedPrimitive<uint32, TYPE_UINT32> of protobuf 2.6.1, with the out-of-line ReadPrimitive the
// image calls.
static inline bool ReadRepeatedPrimitive(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                                         ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values)
{
  (void)tag_size;  // unused.
  ::google::protobuf::uint32 value;
  if (!sub_0000000140711F50(input, &value)) return false;
  values->Add(value);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!sub_0000000140711F50(input, &value)) return false;
    values->AddAlreadyReserved(value);
    elements_already_reserved--;
  }
  return true;
}

void sub_0000000140A7D050(void* a1, void* a2, __int64 a3);   // 0x0000000140A7D050
bool sub_0000000140735CE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int32>* value);   // 0x0000000140735CE0
bool sub_00000001407360B0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int32>* values);   // 0x00000001407360B0

struct Message_1407335A0
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    ::google::protobuf::int32 field1_;                      // 0x18
    ::google::protobuf::int32 field2_;                      // 0x1C
    ::google::protobuf::RepeatedField< ::google::protobuf::int32> field3_;// 0x20
    int field4_;                                            // 0x30
    ::google::protobuf::uint32 field5_;                     // 0x34
    ::google::protobuf::string* field6_;                    // 0x38
    ::google::protobuf::uint32 field7_;                     // 0x40
    ::google::protobuf::uint32 field8_;                     // 0x44
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field10_;// 0x48
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field11_;// 0x58
    ::google::protobuf::uint32 field9_;                     // 0x68
    bool field12_;                                          // 0x6C
    bool field13_;                                          // 0x6D
    bool field14_;                                          // 0x6E
    bool field15_;                                          // 0x6F
    ::google::protobuf::int32 field17_;                     // 0x70
    bool field16_;                                          // 0x74
    bool field18_;                                          // 0x75
    bool field19_;                                          // 0x76
    bool field20_;                                          // 0x77
    ::google::protobuf::int32 field21_;                     // 0x78
    ::google::protobuf::int32 field22_;                     // 0x7C
    ::google::protobuf::int32 field23_;                     // 0x80
    ::google::protobuf::uint32 field24_;                    // 0x84
    ::google::protobuf::uint32 field25_;                    // 0x88
    ::google::protobuf::int32 field26_;                     // 0x8C
    ::google::protobuf::int32 field27_;                     // 0x90

    inline ::google::protobuf::string* mutable_field6() {
      _has_bits_[0] |= 0x00000020u;
      if (field6_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field6_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field6_;
    }
};

// 0x00000001407335A0
bool sub_00000001407335A0(Message_1407335A0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional int32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_(sub_000000014071FC60(input, &pThis->field1_));
          pThis->_has_bits_[0] |= 0x00000001u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional int32 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_(sub_000000014071FC60(input, &pThis->field2_));
          pThis->_has_bits_[0] |= 0x00000002u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // repeated int32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_0000000140735CE0(1, 24, input, &pThis->field3_)));
        } else if (tag == 26) {
          DO_((sub_00000001407360B0(input, &pThis->field3_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional enum field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          {
            int value;
            DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
            switch (value) {
              case 0:
              case 1:
              case 2:
              case 3:
              case 4:
              case 5:
              case 6:
              case 7:
              case 8:
                pThis->_has_bits_[0] |= 0x00000008u;
                pThis->field4_ = value;
                break;
              default:
                sub_0000000140A7D050(&pThis->_unknown_fields_, reinterpret_cast<void*>((unsigned long long)4), value);
                break;
            }
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint32 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_(sub_0000000140711F50(input, &pThis->field5_));
          pThis->_has_bits_[0] |= 0x00000010u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional string field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field6()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field6_, ::google::protobuf::internal::WireFormat::PARSE, "field6"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional uint32 field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_(sub_0000000140711F50(input, &pThis->field7_));
          pThis->_has_bits_[0] |= 0x00000040u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // optional uint32 field8 = 8;
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_(sub_0000000140711F50(input, &pThis->field8_));
          pThis->_has_bits_[0] |= 0x00000080u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // optional uint32 field9 = 9;
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_(sub_0000000140711F50(input, &pThis->field9_));
          pThis->_has_bits_[0] |= 0x00000100u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        break;
      }

      // repeated uint32 field10 = 10;
      case 10: {
        if (tag == 80) {
         parse_field10:
          DO_((ReadRepeatedPrimitive(1, 80, input, &pThis->field10_)));
        } else if (tag == 82) {
          DO_((sub_0000000140736280(input, &pThis->field10_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        if (input->ExpectTag(88)) goto parse_field11;
        break;
      }

      // repeated uint32 field11 = 11;
      case 11: {
        if (tag == 88) {
         parse_field11:
          DO_((ReadRepeatedPrimitive(1, 88, input, &pThis->field11_)));
        } else if (tag == 90) {
          DO_((sub_0000000140736280(input, &pThis->field11_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_field11;
        if (input->ExpectTag(96)) goto parse_field12;
        break;
      }

      // optional bool field12 = 12;
      case 12: {
        if (tag == 96) {
         parse_field12:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field12_)));
          pThis->_has_bits_[0] |= 0x00000800u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(104)) goto parse_field13;
        break;
      }

      // optional bool field13 = 13;
      case 13: {
        if (tag == 104) {
         parse_field13:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field13_)));
          pThis->_has_bits_[0] |= 0x00001000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_field14;
        break;
      }

      // optional bool field14 = 14;
      case 14: {
        if (tag == 112) {
         parse_field14:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field14_)));
          pThis->_has_bits_[0] |= 0x00002000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_field15;
        break;
      }

      // optional bool field15 = 15;
      case 15: {
        if (tag == 120) {
         parse_field15:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field15_)));
          pThis->_has_bits_[0] |= 0x00004000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(128)) goto parse_field16;
        break;
      }

      // optional bool field16 = 16;
      case 16: {
        if (tag == 128) {
         parse_field16:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field16_)));
          pThis->_has_bits_[0] |= 0x00008000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(136)) goto parse_field17;
        break;
      }

      // optional int32 field17 = 17;
      case 17: {
        if (tag == 136) {
         parse_field17:
          DO_(sub_000000014071FC60(input, &pThis->field17_));
          pThis->_has_bits_[0] |= 0x00010000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(144)) goto parse_field18;
        break;
      }

      // optional bool field18 = 18;
      case 18: {
        if (tag == 144) {
         parse_field18:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field18_)));
          pThis->_has_bits_[0] |= 0x00020000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_field19;
        break;
      }

      // optional bool field19 = 19;
      case 19: {
        if (tag == 152) {
         parse_field19:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field19_)));
          pThis->_has_bits_[0] |= 0x00040000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(160)) goto parse_field20;
        break;
      }

      // optional bool field20 = 20;
      case 20: {
        if (tag == 160) {
         parse_field20:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field20_)));
          pThis->_has_bits_[0] |= 0x00080000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(168)) goto parse_field21;
        break;
      }

      // optional int32 field21 = 21;
      case 21: {
        if (tag == 168) {
         parse_field21:
          DO_(sub_000000014071FC60(input, &pThis->field21_));
          pThis->_has_bits_[0] |= 0x00100000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(176)) goto parse_field22;
        break;
      }

      // optional int32 field22 = 22;
      case 22: {
        if (tag == 176) {
         parse_field22:
          DO_(sub_000000014071FC60(input, &pThis->field22_));
          pThis->_has_bits_[0] |= 0x00200000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(184)) goto parse_field23;
        break;
      }

      // optional int32 field23 = 23;
      case 23: {
        if (tag == 184) {
         parse_field23:
          DO_(sub_000000014071FC60(input, &pThis->field23_));
          pThis->_has_bits_[0] |= 0x00400000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(192)) goto parse_field24;
        break;
      }

      // optional uint32 field24 = 24;
      case 24: {
        if (tag == 192) {
         parse_field24:
          DO_(sub_0000000140711F50(input, &pThis->field24_));
          pThis->_has_bits_[0] |= 0x00800000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(200)) goto parse_field25;
        break;
      }

      // optional uint32 field25 = 25;
      case 25: {
        if (tag == 200) {
         parse_field25:
          DO_(sub_0000000140711F50(input, &pThis->field25_));
          pThis->_has_bits_[0] |= 0x01000000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(208)) goto parse_field26;
        break;
      }

      // optional int32 field26 = 26;
      case 26: {
        if (tag == 208) {
         parse_field26:
          DO_(sub_000000014071FC60(input, &pThis->field26_));
          pThis->_has_bits_[0] |= 0x02000000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(216)) goto parse_field27;
        break;
      }

      // optional int32 field27 = 27;
      case 27: {
        if (tag == 216) {
         parse_field27:
          DO_(sub_000000014071FC60(input, &pThis->field27_));
          pThis->_has_bits_[0] |= 0x04000000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, &pThis->_unknown_fields_));
        break;
      }
    }
  }
success:
  return true;
failure:
  return false;
#undef DO_
}
