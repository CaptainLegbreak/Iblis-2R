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
struct Message_141270300;
struct RepeatedPtrField_141270300 { char aData[0x18]; };
Message_141270300* sub_0000000141270300(RepeatedPtrField_141270300* pField);   // 0x0000000141270300
struct Message_1411918C0;
struct RepeatedPtrField_1411918C0 { char aData[0x18]; };
Message_1411918C0* sub_00000001412703B0(RepeatedPtrField_1411918C0* pField);   // 0x00000001412703B0
struct Message_14015C740;
struct Array_140A692E0 { char aData[0x18]; };
Message_14015C740* sub_0000000141270460(Array_140A692E0* pField);   // 0x0000000141270460
struct SubMessage_141199C50;
bool sub_00000001411AC5C0(::google::protobuf::io::CodedInputStream* input, SubMessage_141199C50* value);   // 0x00000001411AC5C0
// inferred: the last string is reached through an object that holds the array and the index (the array is loaded first)
struct ElementAt
{
    const ::google::protobuf::string* const* ppElements;
    __int64 nIndex;
    ElementAt(const ::google::protobuf::string* const* pp, int n) : ppElements(pp), nIndex(n) {}
    const ::google::protobuf::string& operator*() const { return *ppElements[nIndex]; }
};
struct ProtoString_1413B9650;
struct RepeatedPtrField_140690780
{
    ProtoString_1413B9650** ppElements;   // 0x00
    int nCurrentSize;                     // 0x08
    int nAllocated;                       // 0x0C
    int nCapacity;                        // 0x10
};
ProtoString_1413B9650* sub_0000000140690780(RepeatedPtrField_140690780* pField);   // 0x0000000140690780
class Object_14126C9F0
{
public:
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014126CC80
};
namespace bgs
{
namespace protocol
{
class ErrorInfo
{
public:
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014126C070
};
}
}

struct Message_14126DB40
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    ::google::protobuf::uint32 field1_;                     // 0x18
    ::google::protobuf::uint32 field2_;                     // 0x1C
    ::google::protobuf::uint64 field4_;                     // 0x20
    ::google::protobuf::uint32 field3_;                     // 0x28
    ::google::protobuf::uint32 field5_;                     // 0x2C
    RepeatedPtrField_141270300 field7_;                     // 0x30
    ::google::protobuf::uint32 field6_;                     // 0x48
    bool field9_;                                           // 0x4C
    char unk0x4D[0x3];
    ::google::protobuf::uint64 field8_;                     // 0x50
    RepeatedPtrField_1411918C0 field10_;                    // 0x58
    ::google::protobuf::string* field13_;                   // 0x70
    Array_140A692E0 field14_;                               // 0x78
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field15_;// 0x90
    ::google::protobuf::uint32 field11_;                    // 0xA8
    ::google::protobuf::uint32 field18_;                    // 0xAC
    ::google::protobuf::string* field16_;                   // 0xB0
    ::google::protobuf::string* field17_;                   // 0xB8
    ::google::protobuf::string* field20_;                   // 0xC0
    ::google::protobuf::uint32 field19_;                    // 0xC8

    inline ::google::protobuf::string* mutable_field13() {
      _has_bits_[0] |= 0x00000800u;
      if (field13_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field13_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field13_;
    }

    inline ::google::protobuf::string* mutable_field16() {
      _has_bits_[0] |= 0x00004000u;
      if (field16_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field16_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field16_;
    }

    inline ::google::protobuf::string* mutable_field17() {
      _has_bits_[0] |= 0x00008000u;
      if (field17_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field17_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field17_;
    }

    inline ::google::protobuf::string* mutable_field20() {
      _has_bits_[0] |= 0x00040000u;
      if (field20_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field20_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field20_;
    }

    inline int field15_size() const { return field15_.size(); }
    inline const ::google::protobuf::string& field15(int index) const { GOOGLE_DCHECK_GE(index, 0); ElementAt tElement(field15_.data(), index); return *tElement; }
};

// 0x000000014126DB40
bool sub_000000014126DB40(Message_14126DB40* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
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
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_(sub_0000000140711F50(input, &pThis->field3_));
          pThis->_has_bits_[0] |= 0x00000004u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional u64 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field4_)));
          pThis->_has_bits_[0] |= 0x00000008u;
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
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional uint32 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_(sub_0000000140711F50(input, &pThis->field6_));
          pThis->_has_bits_[0] |= 0x00000020u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // repeated message field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, reinterpret_cast<bgs::protocol::ErrorInfo*>(sub_0000000141270300(&pThis->field7_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // optional u64 field8 = 8;
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field8_)));
          pThis->_has_bits_[0] |= 0x00000080u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // optional bool field9 = 9;
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field9_)));
          pThis->_has_bits_[0] |= 0x00000100u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // repeated message field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_00000001411AC5C0(input, reinterpret_cast<SubMessage_141199C50*>(sub_00000001412703B0(&pThis->field10_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        if (input->ExpectTag(93)) goto parse_field11;
        break;
      }

      // optional fixed32 field11 = 11;
      case 11: {
        if (tag == 93) {
         parse_field11:
          DO_(sub_0000000140753F60(input, &pThis->field11_));
          pThis->_has_bits_[0] |= 0x00000400u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional string field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field13()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field13_, ::google::protobuf::internal::WireFormat::PARSE, "field13"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(114)) goto parse_field14;
        break;
      }

      // repeated message field14 = 14;
      case 14: {
        if (tag == 114) {
         parse_field14:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, reinterpret_cast<Object_14126C9F0*>(sub_0000000141270460(&pThis->field14_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(114)) goto parse_field14;
        if (input->ExpectTag(122)) goto parse_field15;
        break;
      }

      // repeated string field15 = 15;
      case 15: {
        if (tag == 122) {
         parse_field15:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, reinterpret_cast<::google::protobuf::string*>(sub_0000000140690780(reinterpret_cast<RepeatedPtrField_140690780*>(&pThis->field15_)))));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field15(pThis->field15_size() - 1), ::google::protobuf::internal::WireFormat::PARSE, "field15"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(122)) goto parse_field15;
        if (input->ExpectTag(130)) goto parse_field16;
        break;
      }

      // optional bytes field16 = 16;
      case 16: {
        if (tag == 130) {
         parse_field16:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field16()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(138)) goto parse_field17;
        break;
      }

      // optional bytes field17 = 17;
      case 17: {
        if (tag == 138) {
         parse_field17:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field17()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(144)) goto parse_field18;
        break;
      }

      // optional uint32 field18 = 18;
      case 18: {
        if (tag == 144) {
         parse_field18:
          DO_(sub_0000000140711F50(input, &pThis->field18_));
          pThis->_has_bits_[0] |= 0x00010000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_field19;
        break;
      }

      // optional uint32 field19 = 19;
      case 19: {
        if (tag == 152) {
         parse_field19:
          DO_(sub_0000000140711F50(input, &pThis->field19_));
          pThis->_has_bits_[0] |= 0x00020000u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(162)) goto parse_field20;
        break;
      }

      // optional string field20 = 20;
      case 20: {
        if (tag == 162) {
         parse_field20:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field20()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field20_, ::google::protobuf::internal::WireFormat::PARSE, "field20"));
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
