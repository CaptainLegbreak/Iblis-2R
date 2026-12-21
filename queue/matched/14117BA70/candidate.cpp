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

class Message_14118F2C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118F2C0>(int field_number, const Message_14118F2C0& value, uint8* target);   // 0x000000014118EFD0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14118F360 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x000000014117A4A0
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118F360>(int field_number, const Message_14118F360& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_14118F360::GetCachedSize(), target);
  return value.Message_14118F360::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141179130 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x0000000141178F40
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141179130>(int field_number, const Message_141179130& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141179130::GetCachedSize(), target);
  return value.Message_141179130::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14118F460 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118F460>(int field_number, const Message_14118F460& value, uint8* target);   // 0x000000014118F090
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14118F530 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118F530>(int field_number, const Message_14118F530& value, uint8* target);   // 0x000000014118F1C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14117BC20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14118F2C0& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14118F360& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_141179130& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_14118F460& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_14118F530& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14117BC20* default_instance_;   // 0x0000000141E0F928
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    Message_14118F2C0* field_20_;   // 0x20
    Message_14118F360* field_28_;   // 0x28
    Message_141179130* field_30_;   // 0x30
    Message_14118F460* field_38_;   // 0x38
    Message_14118F530* field_40_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
};

// 0x000000014117BA70
::google::protobuf::uint8* Message_14117BC20::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(1, this->field_18(), target);
  }

  // optional .Message_14118F2C0 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  // optional .Message_14118F360 field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_28(), target);
  }

  // optional .Message_141179130 field_30 = 4;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_30(), target);
  }

  // optional .Message_14118F460 field_38 = 5;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        5, this->field_38(), target);
  }

  // optional .Message_14118F530 field_40 = 6;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_40(), target);
  }

  // optional uint64 field_48 = 7;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(7, this->field_48(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
