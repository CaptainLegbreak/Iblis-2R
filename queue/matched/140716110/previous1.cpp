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

class Message_140716460_18 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_140716460_18::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(1, this->field_18(), target);
  }

  // optional uint64 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(2, this->field_20(), target);
  }

  // optional string field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_28(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_140716460_18>(int field_number, const Message_140716460_18& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_140716460_18::GetCachedSize(), target);
  return value.Message_140716460_18::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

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

class Object_14074FD50 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_14074FD50>(int field_number, const Object_14074FD50& value, uint8* target);   // 0x0000000140717C70
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407569E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407569E0>(int field_number, const Message_1407569E0& value, uint8* target);   // 0x0000000140717D90
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407185E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407185E0>(int field_number, const Message_1407185E0& value, uint8* target);   // 0x0000000140717ED0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140718670 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_140718670>(int field_number, const Message_140718670& value, uint8* target);   // 0x0000000140717FA0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14074A230 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_14074A230>(int field_number, const Object_14074A230& value, uint8* target);   // 0x00000001407180C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_1407510D0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_1407510D0>(int field_number, const Object_1407510D0& value, uint8* target);   // 0x0000000140718140
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407187B0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407187B0>(int field_number, const Message_1407187B0& value, uint8* target);   // 0x00000001407181C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407188E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407188E0>(int field_number, const Message_1407188E0& value, uint8* target);   // 0x00000001407182D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14074D530 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_14074D530>(int field_number, const Object_14074D530& value, uint8* target);   // 0x0000000140718340
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_1407532A0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_1407532A0>(int field_number, const Object_1407532A0& value, uint8* target);   // 0x00000001407183C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407189B0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407189B0>(int field_number, const Message_1407189B0& value, uint8* target);   // 0x00000001407184C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140716460 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140716460_18& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Object_140748C30& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Object_14074FD50& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_1407569E0& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1407185E0& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_140718670& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Object_14074A230& field_48() const { return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const Object_1407510D0& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_1407187B0& field_58() const { return field_58_ != NULL ? *field_58_ : *default_instance_->field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const Message_1407188E0& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const Object_14074D530& field_68() const { return field_68_ != NULL ? *field_68_ : *default_instance_->field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const Object_1407532A0& field_70() const { return field_70_ != NULL ? *field_70_ : *default_instance_->field_70_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const Message_1407189B0& field_78() const { return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140716460* default_instance_;   // 0x0000000141DDCD18
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140716460_18* field_18_;   // 0x18
    Object_140748C30* field_20_;   // 0x20
    Object_14074FD50* field_28_;   // 0x28
    Message_1407569E0* field_30_;   // 0x30
    Message_1407185E0* field_38_;   // 0x38
    Message_140718670* field_40_;   // 0x40
    Object_14074A230* field_48_;   // 0x48
    Object_1407510D0* field_50_;   // 0x50
    Message_1407187B0* field_58_;   // 0x58
    Message_1407188E0* field_60_;   // 0x60
    Object_14074D530* field_68_;   // 0x68
    Object_1407532A0* field_70_;   // 0x70
    Message_1407189B0* field_78_;   // 0x78
};

// 0x0000000140716110
::google::protobuf::uint8* Message_140716460::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_140716460_18 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional .Object_140748C30 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  // optional .Object_14074FD50 field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_28(), target);
  }

  // optional .Message_1407569E0 field_30 = 4;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_30(), target);
  }

  // optional .Message_1407185E0 field_38 = 5;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        5, this->field_38(), target);
  }

  // optional .Message_140718670 field_40 = 6;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_40(), target);
  }

  // optional .Object_14074A230 field_48 = 7;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        7, this->field_48(), target);
  }

  // optional .Object_1407510D0 field_50 = 8;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        8, this->field_50(), target);
  }

  // optional .Message_1407187B0 field_58 = 9;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        9, this->field_58(), target);
  }

  // optional .Message_1407188E0 field_60 = 10;
  if (has_field_60()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        10, this->field_60(), target);
  }

  // optional .Object_14074D530 field_68 = 11;
  if (has_field_68()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        11, this->field_68(), target);
  }

  // optional .Object_1407532A0 field_70 = 12;
  if (has_field_70()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        12, this->field_70(), target);
  }

  // optional .Message_1407189B0 field_78 = 13;
  if (has_field_78()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        13, this->field_78(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
