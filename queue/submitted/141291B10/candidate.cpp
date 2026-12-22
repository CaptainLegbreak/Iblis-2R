// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_141295F70 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141295F70>(int field_number, const Message_141295F70& value, uint8* target);   // 0x0000000141295EE0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141292630 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141292630>(int field_number, const Message_141292630& value, uint8* target);   // 0x0000000141295380
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295830 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141295830>(int field_number, const Message_141295830& value, uint8* target);   // 0x00000001412954F0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295910 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141295910>(int field_number, const Message_141295910& value, uint8* target);   // 0x0000000141295600
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295A50 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141295A50>(int field_number, const Message_141295A50& value, uint8* target);   // 0x0000000141295680
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141295CE0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141295CE0>(int field_number, const Message_141295CE0& value, uint8* target);   // 0x0000000141295780
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141291C10 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141295F70& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_20() const { return field_20_; }
    inline bool has_case3() const { return union_28_case_ == 3; }
    inline const Message_141292630& case3() const { return *union_28_.case3_; }
    inline bool has_case4() const { return union_28_case_ == 4; }
    inline const Message_141295830& case4() const { return *union_28_.case4_; }
    inline bool has_case5() const { return union_28_case_ == 5; }
    inline const Message_141295910& case5() const { return *union_28_.case5_; }
    inline bool has_case6() const { return union_28_case_ == 6; }
    inline const Message_141295A50& case6() const { return *union_28_.case6_; }
    inline bool has_case7() const { return union_28_case_ == 7; }
    inline const Message_141295CE0& case7() const { return *union_28_.case7_; }
    inline bool has_case8() const { return union_28_case_ == 8; }
    inline const Message_141295A50& case8() const { return *union_28_.case8_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141291C10* default_instance_;   // 0x0000000141E103A0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141295F70* field_18_;   // 0x18
    bool field_20_;   // 0x20
    union { Message_141292630* case3_; Message_141295830* case4_; Message_141295910* case5_; Message_141295A50* case6_; Message_141295CE0* case7_; Message_141295A50* case8_; } union_28_;   // 0x28
    ::google::protobuf::uint32 union_28_case_;   // 0x30
};

// 0x0000000141291B10
::google::protobuf::uint8* Message_141291C10::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_141295F70 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional bool field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->field_20(), target);
  }

  // optional .Message_141292630 case3 = 3;
  if (has_case3()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->case3(), target);
  }

  // optional .Message_141295830 case4 = 4;
  if (has_case4()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->case4(), target);
  }

  // optional .Message_141295910 case5 = 5;
  if (has_case5()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        5, this->case5(), target);
  }

  // optional .Message_141295A50 case6 = 6;
  if (has_case6()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->case6(), target);
  }

  // optional .Message_141295CE0 case7 = 7;
  if (has_case7()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        7, this->case7(), target);
  }

  // optional .Message_141295A50 case8 = 8;
  if (has_case8()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        8, this->case8(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
