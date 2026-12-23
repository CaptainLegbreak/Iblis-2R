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
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
struct ExtensionSet_1412A5CC0 { char aData[0x28]; };
bool sub_0000000140AB2A90(ExtensionSet_1412A5CC0* pSet, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, const void* pDefault, ::google::protobuf::UnknownFieldSet* unknown_fields);   // 0x0000000140AB2A90
void sub_0000000140A7D050(void* a1, void* a2, __int64 a3);   // 0x0000000140A7D050
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E10420;   // 0x0000000141E10420
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141E10408;   // 0x0000000141E10408
// the field's default text
static inline ::google::protobuf::string* DefaultField10() { return reinterpret_cast<::google::protobuf::string*>(g_0000000141E10408); }
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Message_140C31730;
struct Array_140A692E0 { char aData[0x18]; };
Message_140C31730* sub_000000014111FB90(Array_140A692E0* pField);   // 0x000000014111FB90
struct Message_141198C10;
bool sub_0000000141199900(::google::protobuf::io::CodedInputStream* input, Message_141198C10* value);   // 0x0000000141199900
struct Message_14129F220;
struct RepeatedPtrField_14129F220 { char aData[0x18]; };
Message_14129F220* sub_000000014129F220(RepeatedPtrField_14129F220* pField);   // 0x000000014129F220
struct Message_1412A4C30;
bool sub_00000001412A4C30(Message_1412A4C30* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001412A4C30
struct Msg_1412A4C30
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input) { return sub_00000001412A4C30(reinterpret_cast<Message_1412A4C30*>(this), input); }
};

struct Message_14129B5F0
{
    const void* pVtbl;                                      // 0x00
    ExtensionSet_1412A5CC0 _extensions_;                    // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];               // 0x38
    char unk0x3C[0x4];
    ::google::protobuf::uint32 field1_;                     // 0x40
    ::google::protobuf::uint32 field2_;                     // 0x44
    Array_140A692E0 field3_;                                // 0x48
    RepeatedPtrField_14129F220 field4_;                     // 0x60
    ::google::protobuf::uint32 field6_;                     // 0x78
    int field7_;                                            // 0x7C
    ::google::protobuf::string* field8_;                    // 0x80
    ::google::protobuf::string* field10_;                   // 0x88
    ::google::protobuf::uint32 field11_;                    // 0x90
    bool field13_;                                          // 0x94

    inline ::google::protobuf::string* mutable_field8() {
      _has_bits_[0] |= 0x00000040u;
      if (field8_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field8_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field8_;
    }

    inline ::google::protobuf::string* mutable_field10() {
      _has_bits_[0] |= 0x00000080u;
      if (field10_ == DefaultField10()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        ::google::protobuf::string* pNew = static_cast< ::google::protobuf::string*>(GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16));
        if (pNew != NULL)
          sub_000000014005CDA0(pNew, DefaultField10()->data(), DefaultField10()->size());
        field10_ = pNew;
      }
      return field10_;
    }
};

// 0x000000014129B5F0
bool sub_000000014129B5F0(Message_14129B5F0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_(sub_0000000140711F50(input, &pThis->field1_));
          pThis->_has_bits_[0] |= 0x00000001u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional uint32 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_(sub_0000000140711F50(input, &pThis->field2_));
          pThis->_has_bits_[0] |= 0x00000002u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated message field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000141199900(input, reinterpret_cast<Message_141198C10*>(sub_000000014111FB90(&pThis->field3_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated message field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, reinterpret_cast<Msg_1412A4C30*>(sub_000000014129F220(&pThis->field4_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional uint32 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_(sub_0000000140711F50(input, &pThis->field6_));
          pThis->_has_bits_[0] |= 0x00000010u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional enum field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          {
            int value;
            DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
            switch (value) {
              case 1:
              case 2:
              case 3:
              case 4:
                pThis->_has_bits_[0] |= 0x00000020u;
                pThis->field7_ = value;
                break;
              default:
                sub_0000000140A7D050(&pThis->_unknown_fields_, reinterpret_cast<void*>((unsigned long long)7), value);
                break;
            }
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional string field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field8()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field8_, ::google::protobuf::internal::WireFormat::PARSE, "field8"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional string field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field10()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field10_, ::google::protobuf::internal::WireFormat::PARSE, "field10"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(93)) goto parse_field11;
        break;
      }

      // optional fixed32 field11 = 11;
      case 11: {
        if (tag == 93) {
         parse_field11:
          DO_(sub_0000000140753F60(input, &pThis->field11_));
          pThis->_has_bits_[0] |= 0x00000100u;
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
          pThis->_has_bits_[0] |= 0x00000200u;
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
        if (800u <= tag && tag < 80000u) {
          DO_(sub_0000000140AB2A90(&pThis->_extensions_, tag, input, g_0000000141E10420, &pThis->_unknown_fields_));
          continue;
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
