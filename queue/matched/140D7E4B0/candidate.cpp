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

class Object_140748C30 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_140748C30>(int field_number, const Object_140748C30& value, uint8* target);   // 0x00000001407131E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14075B6A0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x000000014075BEE0
    // iblis: differs this is the message's SerializeWithCachedSizesToArray (slot 10 of its vtable), called directly
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_14075B6A0>(int field_number, const Object_14075B6A0& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Object_14075B6A0::GetCachedSize(), target);
  return value.Object_14075B6A0::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407408A0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x0000000140740650
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407408A0>(int field_number, const Message_1407408A0& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1407408A0::GetCachedSize(), target);
  return value.Message_1407408A0::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140D7E670 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Object_140748C30& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Object_14075B6A0& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Object_14075B6A0& field_38(int index) const { return field_38_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_1407408A0& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140D7E670* default_instance_;   // 0x0000000141DEB900
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Object_140748C30* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Object_14075B6A0 > field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Object_14075B6A0 > field_38_;   // 0x38
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
    Message_1407408A0* field_60_;   // 0x60
};

// 0x0000000140D7E4B0
::google::protobuf::uint8* Message_140D7E670::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Object_140748C30 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // repeated .Object_14075B6A0 field_20 = 2;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(i), target);
  }

  // repeated .Object_14075B6A0 field_38 = 3;
  for (int i = 0; i < this->field_38_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_38(i), target);
  }

  // optional uint64 field_50 = 4;
  if (has_field_50()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(4, this->field_50(), target);
  }

  // optional uint64 field_58 = 5;
  if (has_field_58()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(5, this->field_58(), target);
  }

  // optional .Message_1407408A0 field_60 = 6;
  if (has_field_60()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_60(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
