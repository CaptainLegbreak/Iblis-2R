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
// inferred: the last string is reached through an object that holds the array and the index (the array is loaded first)
struct ElementAt
{
    const ::google::protobuf::string* const* ppElements;
    __int64 nIndex;
    ElementAt(const ::google::protobuf::string* const* pp, int n) : ppElements(pp), nIndex(n) {}
    const ::google::protobuf::string& operator*() const { return *ppElements[nIndex]; }
};
struct ProtoString_1413B9650;
struct RepeatedPtrField_140690780;
ProtoString_1413B9650* sub_0000000140690780(RepeatedPtrField_140690780* pField);   // 0x0000000140690780
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140736280
bool sub_0000000140735EB0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140735EB0

struct Message_1412B3660
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    ::google::protobuf::string* field2_;                    // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field3_;// 0x20
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field4_;// 0x38
    char unk0x48[0x4];
    ::google::protobuf::uint32 field1_;                     // 0x4C
    bool field5_;                                           // 0x50
    bool field6_;                                           // 0x51
    char unk0x52[0x6];
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field9_;// 0x58
    char unk0x68[0x8];
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field10_;// 0x70
    char unk0x80[0x4];
    ::google::protobuf::uint32 field7_;                     // 0x84

    inline ::google::protobuf::string* mutable_field2() {
      _has_bits_[0] |= 0x00000002u;
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }

    inline int field3_size() const { return field3_.size(); }
    inline const ::google::protobuf::string& field3(int index) const { GOOGLE_DCHECK_GE(index, 0); ElementAt tElement(field3_.data(), index); return *tElement; }
};

// 0x00000001412B3660
bool sub_00000001412B3660(Message_1412B3660* pThis, ::google::protobuf::io::CodedInputStream* input)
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
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional string field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field2_, ::google::protobuf::internal::WireFormat::PARSE, "field2"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated string field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, reinterpret_cast<::google::protobuf::string*>(sub_0000000140690780(reinterpret_cast<RepeatedPtrField_140690780*>(&pThis->field3_)))));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field3(pThis->field3_size() - 1), ::google::protobuf::internal::WireFormat::PARSE, "field3"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated uint32 field4 [packed = true] = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_((sub_0000000140736280(input, &pThis->field4_)));
        } else if (tag == 32) {
          DO_((sub_0000000140735EB0(1, 34, input, &pThis->field4_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional bool field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field5_)));
          pThis->_has_bits_[0] |= 0x00000010u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional bool field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field6_)));
          pThis->_has_bits_[0] |= 0x00000020u;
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
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // repeated uint32 field9 [packed = true] = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_((sub_0000000140736280(input, &pThis->field9_)));
        } else if (tag == 72) {
          DO_((sub_0000000140735EB0(1, 74, input, &pThis->field9_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // repeated uint32 field10 [packed = true] = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_((sub_0000000140736280(input, &pThis->field10_)));
        } else if (tag == 80) {
          DO_((sub_0000000140735EB0(1, 82, input, &pThis->field10_)));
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
