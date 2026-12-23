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

class Message_140731170_20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_28() const { return field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
    bool field_28_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_140731170_20::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(1, this->field_18(), target);
  }

  // optional uint64 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(2, this->field_20(), target);
  }

  // optional bool field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_28(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_140731170_20>(int field_number, const Message_140731170_20& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_140731170_20::GetCachedSize(), target);
  return value.Message_140731170_20::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407255D0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407255D0>(int field_number, const Message_1407255D0& value, uint8* target);   // 0x0000000140724E40
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140725350 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_140725350>(int field_number, const Message_140725350& value, uint8* target);   // 0x0000000140724F20
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407254D0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407254D0>(int field_number, const Message_1407254D0& value, uint8* target);   // 0x0000000140725090
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_14073D6E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Object_14073D6E0>(int field_number, const Object_14073D6E0& value, uint8* target);   // 0x00000001407251B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407408A0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407408A0>(int field_number, const Message_1407408A0& value, uint8* target);   // 0x00000001407252D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14075FCA0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x000000014075FAD0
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14075FCA0>(int field_number, const Message_14075FCA0& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_14075FCA0::GetCachedSize(), target);
  return value.Message_14075FCA0::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_140731170 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Object_140748C30& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_140731170_20& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_1407255D0& field_28(int index) const { return field_28_.Get(index); }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_140725350& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1407254D0& field_48() const { return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Object_14073D6E0& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Message_1407408A0& field_58() const { return field_58_ != NULL ? *field_58_ : *default_instance_->field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const Message_14075FCA0& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140731170* default_instance_;   // 0x0000000141DDCDB8
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Object_140748C30* field_18_;   // 0x18
    Message_140731170_20* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1407255D0 > field_28_;   // 0x28
    Message_140725350* field_40_;   // 0x40
    Message_1407254D0* field_48_;   // 0x48
    Object_14073D6E0* field_50_;   // 0x50
    Message_1407408A0* field_58_;   // 0x58
    Message_14075FCA0* field_60_;   // 0x60
};

// 0x0000000140730F10
::google::protobuf::uint8* Message_140731170::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Object_140748C30 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional .Message_140731170_20 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  // repeated .Message_1407255D0 field_28 = 3;
  for (int i = 0; i < this->field_28_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_28(i), target);
  }

  // optional .Message_140725350 field_40 = 4;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_40(), target);
  }

  // optional .Message_1407254D0 field_48 = 5;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        5, this->field_48(), target);
  }

  // optional .Object_14073D6E0 field_50 = 6;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_50(), target);
  }

  // optional .Message_1407408A0 field_58 = 7;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        7, this->field_58(), target);
  }

  // optional .Message_14075FCA0 field_60 = 8;
  if (has_field_60()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        8, this->field_60(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
