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

class Message_1411D1D40 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_case10() const { return union_20_case_ == 10; }
    inline ::google::protobuf::uint64 case10() const { return union_20_.case10_; }
    inline bool has_case11() const { return union_20_case_ == 11; }
    inline const ::google::protobuf::string& case11() const { return *union_20_.case11_; }
    inline bool has_case12() const { return union_20_case_ == 12; }
    inline const ::google::protobuf::string& case12() const { return *union_20_.case12_; }
    inline bool has_case13() const { return union_20_case_ == 13; }
    inline const ::google::protobuf::string& case13() const { return *union_20_.case13_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    union { ::google::protobuf::uint64 case10_; ::google::protobuf::string* case11_; ::google::protobuf::string* case12_; ::google::protobuf::string* case13_; } union_20_;   // 0x20
    ::google::protobuf::uint32 union_20_case_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_1411D1D40::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->field_18(), target);
  }

  // optional uint64 case10 = 10;
  if (has_case10()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(10, this->case10(), target);
  }

  // optional string case11 = 11;
  if (has_case11()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(11, this->case11(), target);
  }

  // optional string case12 = 12;
  if (has_case12()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(12, this->case12(), target);
  }

  // optional string case13 = 13;
  if (has_case13()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(13, this->case13(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411D1D40>(int field_number, const Message_1411D1D40& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411D1D40::GetCachedSize(), target);
  return value.Message_1411D1D40::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411ACCC0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411ACCC0>(int field_number, const Message_1411ACCC0& value, uint8* target);   // 0x00000001411ACBE0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141240FE0_20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_1411ACCC0& field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_18_;   // 0x18
    ::google::protobuf::uint32 field_30_;   // 0x30
};

__forceinline ::google::protobuf::uint8* Message_141240FE0_20::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_30 = 1;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_30(), target);
  }

  // repeated .Message_1411ACCC0 field_18 = 2;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_18(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141240FE0_20>(int field_number, const Message_141240FE0_20& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141240FE0_20::GetCachedSize(), target);
  return value.Message_141240FE0_20::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141240FE0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411D1D40& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_141240FE0_20& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141240FE0* default_instance_;   // 0x0000000141E10030
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411D1D40* field_18_;   // 0x18
    Message_141240FE0_20* field_20_;   // 0x20
};

// 0x0000000141240E10
::google::protobuf::uint8* Message_141240FE0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_1411D1D40 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional .Message_141240FE0_20 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
